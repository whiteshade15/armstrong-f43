// Independent reviewer search (written before reading the author's code).
// Problem: find N partitions ("classes") of a v-set with given block-size shape such that
//   (a) every pair of points lies together in a block of AT MOST 2 classes
//       (with N*K = 2*C(v,2), K = pairs per class, this forces exactly 2),
//   (b) every two classes share at least MINSH pairs (default 1).
// Consequence used for pruning (switchable with -noexcess):
//   each pair of class c is in exactly one other class => sum_{d!=c} share(c,d) = K
//   => sum_{d!=c} (share(c,d)-MINSH) = E := K - MINSH*(N-1)   for every class c.
// Symmetry breaking (only two steps, both elementary):
//   S1. P0 = the partition into consecutive blocks (relabel points).
//   S2. Let s* = max share over all pairs of classes of a solution. Choose (P0,P1) a pair with
//       share s*.  P1 is taken up to the stabiliser of P0 in Sym(v) (orbit representatives
//       computed by union-find with generators), and the whole search is run with cap share<=s*.
//       With -noexcess: P1 ranges over all orbit reps with share>=MINSH, no cap.
// Branching after P0,P1: pick the pair p (covered <2 times) with fewest live candidate classes
//   containing it; a solution must contain a class through p; branch on its smallest-index such
//   class c (candidates through p with smaller index are deleted from the live list).
// usage: rv v shape N [-min k] [-noexcess] [-allp1] [-first] [-part i n] [-quiet]
#include <bits/stdc++.h>
using namespace std;
typedef unsigned __int128 M;
static inline int pc(M x){return __builtin_popcountll((uint64_t)x)+__builtin_popcountll((uint64_t)(x>>64));}
int v,N,K,MINSH=1,E,CAP; bool useEx=true, firstOnly=false, quiet=false, allp1=false;
vector<int> shapev;
int pid[16][16], npairs;
struct Part{ vector<int> blk; /*point->block id (canonical by first appearance)*/ M mask; };
vector<Part> P; map<vector<int>,int> idx;
vector<int> cur;
void gen(vector<int>&rem){ // rem: remaining block sizes multiset (sorted)
  int f=-1; for(int i=0;i<v;i++) if(cur[i]<0){f=i;break;}
  if(f<0){ // canonicalise block ids by first appearance
    vector<int> mp(16,-1),b(v); int nb=0; for(int i=0;i<v;i++){ if(mp[cur[i]]<0) mp[cur[i]]=nb++; b[i]=mp[cur[i]]; }
    if(idx.count(b)) return; Part q; q.blk=b; q.mask=0;
    for(int i=0;i<v;i++)for(int j=i+1;j<v;j++) if(b[i]==b[j]) q.mask|=(M)1<<pid[i][j];
    idx[b]=P.size(); P.push_back(q); return; }
  static int bid=0;
  for(size_t t=0;t<rem.size();t++){ if(t>0&&rem[t]==rem[t-1]) continue;
    int s=rem[t]; vector<int> r2=rem; r2.erase(r2.begin()+t);
    int id=100+(bid++); // choose s-1 more points > f among unused
    vector<int> fr; for(int i=f+1;i<v;i++) if(cur[i]<0) fr.push_back(i);
    if((int)fr.size()<s-1) continue;
    vector<int> sel(fr.size(),0); fill(sel.end()-(s-1),sel.end(),1);
    do{ cur[f]=id; for(size_t i=0;i<fr.size();i++) if(sel[i]) cur[fr[i]]=id;
        // remap ids to small
        vector<int> save=cur;
        { map<int,int> mm; for(int i=0;i<v;i++) if(cur[i]>=0){ if(!mm.count(cur[i])){int z=mm.size(); mm[cur[i]]=z;} } for(int i=0;i<v;i++) if(cur[i]>=0) cur[i]=mm[cur[i]]; }
        gen(r2); cur=save;
        cur[f]=-1; for(size_t i=0;i<fr.size();i++) if(sel[i]) cur[fr[i]]=-1;
    }while(next_permutation(sel.begin(),sel.end()));
  }
}
int canonIdx(vector<int> b){ vector<int> mp(16,-1); int nb=0; for(int i=0;i<v;i++){ if(mp[b[i]]<0) mp[b[i]]=nb++; b[i]=mp[b[i]]; } return idx.at(b); }
int applyPerm(int pi,const vector<int>&g){ vector<int> b(v); for(int i=0;i<v;i++) b[g[i]]=P[pi].blk[i]; return canonIdx(b); }
vector<int> uf; int fnd(int x){ while(uf[x]!=x){uf[x]=uf[uf[x]];x=uf[x];} return x; }
// search state
int chosen[32], ex[32]; long long nodes=0, nsol=0; vector<vector<int>> firstSol;
bool compatible(int c,int depth,M twice){
  if(P[c].mask & twice) return false; int tot=0;
  for(int j=0;j<depth;j++){ int s=pc(P[c].mask & P[chosen[j]].mask);
    if(s<MINSH) return false;
    if(s==K) return false; // classes form a set: no repeated class (only matters for mutation runs with -min 0)
    if(useEx){ if(s>CAP) return false; if(ex[j]+s-MINSH>E) return false; tot+=s-MINSH; if(tot>E) return false; }
    else if(s==K) return false; // identical class
  } return true; }
void report(int depth){ nsol++; if(firstSol.empty()){ for(int j=0;j<depth;j++) firstSol.push_back(P[chosen[j]].blk); } }
void rec(int depth,M once,M twice,vector<int>&live){
  nodes++;
  if(depth==N){ // full check
    M all=((M)1<<npairs)-1; if(twice!=all) return; report(depth); return; }
  if(firstOnly&&nsol) return;
  if((int)live.size()<N-depth) return;
  // count candidates per pair
  int cnt[80]; memset(cnt,0,sizeof cnt);
  for(int c:live){ M m=P[c].mask; while(m){ int b; uint64_t lo=(uint64_t)m; if(lo){b=__builtin_ctzll(lo);} else b=64+__builtin_ctzll((uint64_t)(m>>64)); cnt[b]++; m&=m-1; } }
  int best=-1,bc=INT_MAX;
  for(int p=0;p<npairs;p++){ if((twice>>p)&1) continue; int need=((once>>p)&1)?1:2; if(cnt[p]<need) return; if(cnt[p]<bc){bc=cnt[p];best=p;} }
  if(best<0) return; // all pairs covered twice but depth<N : impossible to add a class
  vector<int> through, rest; for(int c:live){ if((P[c].mask>>best)&1) through.push_back(c); else rest.push_back(c);}
  int need=((once>>best)&1)?1:2;
  for(size_t t=0;t<through.size();t++){
    if((int)(through.size()-t)<need) break;
    int c=through[t];
    // choose c
    int saveex[32]; memcpy(saveex,ex,sizeof(int)*depth);
    int tot=0; for(int j=0;j<depth;j++){ int s=pc(P[c].mask&P[chosen[j]].mask); ex[j]+=s-MINSH; tot+=s-MINSH; }
    chosen[depth]=c; ex[depth]=tot;
    M tw2=twice|(once&P[c].mask); M on2=(once^P[c].mask)&~tw2;
    vector<int> nl; nl.reserve(rest.size()+through.size());
    // live candidates for the child: later 'through' ones and 'rest', filtered; keep index order
    { size_t a=t+1,b=0; while(a<through.size()||b<rest.size()){ int x; if(b>=rest.size()||(a<through.size()&&through[a]<rest[b])) x=through[a++]; else x=rest[b++]; if(compatible(x,depth+1,tw2)) nl.push_back(x);} }
    rec(depth+1,on2,tw2,nl);
    memcpy(ex,saveex,sizeof(int)*depth);
  }
}
int main(int argc,char**argv){
  if(argc<4){fprintf(stderr,"usage\n");return 1;}
  v=atoi(argv[1]); { string s=argv[2]; stringstream ss(s); string t; while(getline(ss,t,',')) shapev.push_back(atoi(t.c_str())); }
  N=atoi(argv[3]); int parti=0,partn=1;
  for(int i=4;i<argc;i++){ string a=argv[i]; if(a=="-min") MINSH=atoi(argv[++i]); else if(a=="-noexcess") useEx=false; else if(a=="-first") firstOnly=true; else if(a=="-quiet") quiet=true; else if(a=="-allp1") allp1=true; else if(a=="-part"){parti=atoi(argv[++i]);partn=atoi(argv[++i]);} else {fprintf(stderr,"bad arg %s\n",a.c_str());return 1;} }
  int sum=0; K=0; for(int s:shapev){sum+=s;K+=s*(s-1)/2;} if(sum!=v){fprintf(stderr,"shape sum != v\n");return 1;}
  npairs=0; for(int i=0;i<v;i++)for(int j=i+1;j<v;j++) pid[i][j]=pid[j][i]=npairs++;
  E=K-MINSH*(N-1);
  printf("v=%d shape=%s N=%d K=%d pairs=%d  N*K=%d 2*pairs=%d  MINSH=%d E=%d excess-pruning=%d\n",v,argv[2],N,K,npairs,N*K,2*npairs,MINSH,E,(int)useEx);
  if(N*K>2*npairs){ printf("N*K > 2*pairs: impossible by counting\n"); }
  if(useEx&&E<0){ printf("E<0: impossible by counting. solutions=0\n"); return 0; }
  vector<int> rem=shapev; sort(rem.begin(),rem.end()); cur.assign(v,-1); gen(rem);
  printf("candidate partitions: %zu\n",P.size());
  // P0: consecutive blocks in the order given
  vector<int> b0(v); { int p=0,id=0; for(int s:shapev){ for(int k=0;k<s;k++) b0[p++]=id; id++; } }
  int p0=canonIdx(b0);
  // stabiliser generators of P0
  vector<vector<int>> gens; { int p=0; vector<int> st; for(int s:shapev){ st.push_back(p); for(int k=0;k+1<s;k++){ vector<int> g(v); iota(g.begin(),g.end(),0); swap(g[p+k],g[p+k+1]); gens.push_back(g);} p+=s; }
    for(size_t a=0;a<shapev.size();a++)for(size_t b=a+1;b<shapev.size();b++) if(shapev[a]==shapev[b]){ vector<int> g(v); iota(g.begin(),g.end(),0); for(int k=0;k<shapev[a];k++){ g[st[a]+k]=st[b]+k; g[st[b]+k]=st[a]+k; } gens.push_back(g);} }
  for(auto&g:gens) if(applyPerm(p0,g)!=p0){fprintf(stderr,"generator does not fix P0!\n");return 1;}
  uf.resize(P.size()); iota(uf.begin(),uf.end(),0);
  for(size_t i=0;i<P.size();i++) for(auto&g:gens){ int j=applyPerm(i,g); int a=fnd(i),b=fnd(j); if(a!=b) uf[max(a,b)]=min(a,b); }
  vector<int> reps; for(size_t i=0;i<P.size();i++) if(fnd(i)==(int)i) reps.push_back(i);
  vector<long long> osz(P.size(),0); for(size_t i=0;i<P.size();i++) osz[fnd(i)]++;
  long long W=0;
  printf("orbits of partitions under Stab(P0): %zu\n",reps.size());
  // list of (P1 rep, cap)
  vector<pair<int,int>> jobs;
  for(int r:reps){ if(r==p0) continue; int s=pc(P[r].mask&P[p0].mask); if(s<MINSH) continue;
    if(useEx&&allp1){ if(s-MINSH>E) continue; jobs.push_back({r,E+MINSH}); } /* -allp1: no s* trick, cap = largest share allowed by the excess identity */
    else if(useEx){ if(s-MINSH>E) continue; if(E>0&&s==MINSH) continue; /* some share must exceed MINSH when E>0 */ jobs.push_back({r,s}); }
    else jobs.push_back({r,K}); }
  printf("jobs (P1 representatives): %zu\n",jobs.size());
  long long totsol=0,totnodes=0;
  for(size_t jb=0;jb<jobs.size();jb++){ if((int)(jb%partn)!=parti) continue;
    int p1=jobs[jb].first; CAP=jobs[jb].second; nodes=0; nsol=0;
    int s=pc(P[p1].mask&P[p0].mask);
    chosen[0]=p0; chosen[1]=p1; ex[0]=ex[1]=s-MINSH;
    M tw=P[p0].mask&P[p1].mask; M on=(P[p0].mask^P[p1].mask);
    vector<int> live; for(size_t c=0;c<P.size();c++) if(compatible(c,2,tw)) live.push_back(c);
    if(N==2){ nodes=1; M all=((M)1<<npairs)-1; if(tw==all) report(2);} else rec(2,on,tw,live);
    totsol+=nsol; totnodes+=nodes; W+=nsol*osz[p1];
    if(!quiet){ printf("job %zu/%zu P1=%d orbit=%lld share=%d cap=%d live0=%zu nodes=%lld sol=%lld\n",jb,jobs.size(),p1,osz[p1],s,CAP,live.size(),nodes,nsol); fflush(stdout);}
    if(firstOnly&&totsol) break;
  }
  printf("TOTAL part %d/%d: solutions(with multiplicity over P1 choices)=%lld nodes=%lld\n",parti,partn,totsol,totnodes);
  printf("WEIGHTED sum_jobs sol*orbit = %lld ; in -noexcess or -allp1 mode this equals (N-1) * #(solutions containing P0), i.e. #solutions containing P0 = %lld rem %lld\n",W,W/(N-1),W%(N-1));
  if(!firstSol.empty()){ printf("FIRST SOLUTION as words (rows=points, columns=classes):\n"); for(int i=0;i<v;i++){ for(auto&b:firstSol) printf("%d",b[i]); printf("\n"); } }
  return 0; }
