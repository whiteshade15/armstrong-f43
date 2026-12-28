// Generic exhaustive search: N partitions of M points with given part sizes, every pair of points together in exactly 2
// partitions, any two partitions sharing at least one pair. Partition 0 fixed, no other symmetry reduction.
// usage: gen M N size1 size2 ...   (M <= 12)
#include <bits/stdc++.h>
using namespace std;
typedef unsigned __int128 u128;
int M,N,EXMAX; vector<int> SZ; const int NMAX=16;
int pid[12][12],np; vector<u128> cls; vector<vector<int>> parts;
static inline int pc(u128 x){return __builtin_popcountll((uint64_t)x)+__builtin_popcountll((uint64_t)(x>>64));}
void gen(int lab[],int used,int nparts,vector<int> rem){ // rem: remaining part sizes (multiset)
    int a=-1; for(int i=0;i<M;i++) if(!(used>>i&1)){a=i;break;}
    if(a<0){ u128 m=0; for(int i=0;i<M;i++)for(int j=i+1;j<M;j++) if(lab[i]==lab[j]) m|=(u128)1<<pid[i][j];
        cls.push_back(m); parts.push_back(vector<int>(lab,lab+M)); return;}
    set<int> tried;
    for(size_t r=0;r<rem.size();r++){ int s=rem[r]; if(tried.count(s)) continue; tried.insert(s);
        vector<int> rem2=rem; rem2.erase(rem2.begin()+r);
        // choose s-1 more points above a among unused
        vector<int> fr; for(int i=a+1;i<M;i++) if(!(used>>i&1)) fr.push_back(i);
        int f=fr.size(); if(f<s-1) continue;
        vector<int> sel(f,0); fill(sel.begin(),sel.begin()+s-1,1);
        do{ int u=used|1<<a; lab[a]=nparts; for(int i=0;i<f;i++) if(sel[i]){u|=1<<fr[i]; lab[fr[i]]=nparts;} gen(lab,u,nparts+1,rem2);}while(prev_permutation(sel.begin(),sel.end()));
    }
}
u128 c1,c2; int chosen[NMAX],exArr[NMAX]; long long nodes=0,sols=0,depthCnt[NMAX+1];
void out(){ sols++; printf("SOLUTION\n"); for(int w=0;w<M;w++){ for(int c=0;c<N;c++) printf("%d",parts[chosen[c]][w]); printf("\n"); } fflush(stdout);}
struct Cand{int k; int ex;};
void rec(int d,const vector<Cand>&L,int forcedPair,int minIdx){
    nodes++; depthCnt[d]++;
    if(d==N){ if(c2==(((u128)1<<np)-1)) out(); return; }
    int cnt[66]; memset(cnt,0,sizeof cnt);
    for(auto&c:L){ u128 K=cls[c.k]; uint64_t lo=(uint64_t)K,hi=(uint64_t)(K>>64);
        while(lo){cnt[__builtin_ctzll(lo)]++; lo&=lo-1;} while(hi){cnt[64+__builtin_ctzll(hi)]++; hi&=hi-1;} }
    int best=-1,bc=INT_MAX;
    for(int p=0;p<np;p++){ if((c2>>p)&1) continue; int need=((c1>>p)&1)?1:2; if(cnt[p]<need) return; if(cnt[p]<bc){bc=cnt[p];best=p;} }
    if(best<0) return; // all covered twice but d<N: impossible
    int p = forcedPair>=0? forcedPair : best;
    bool was0=!((c1>>p)&1);
    for(auto&c:L){ u128 K=cls[c.k]; if(!((K>>p)&1)) continue; if(forcedPair>=0 && c.k<minIdx) continue;
        // update excess of chosen classes
        int t[NMAX]; bool ok=true; for(int i=0;i<d;i++){ t[i]=pc(K&cls[chosen[i]]); if(exArr[i]+t[i]-1>EXMAX){ok=false;break;} }
        if(!ok) continue;
        for(int i=0;i<d;i++) exArr[i]+=t[i]-1;
        u128 o1=c1,o2=c2; c2|=c1&K; c1|=K; chosen[d]=c.k; exArr[d]=c.ex;
        vector<Cand> L2; L2.reserve(L.size());
        for(auto&e:L){ if(e.k==c.k) continue; u128 E=cls[e.k]; if(E&c2) continue;
            int tt=pc(E&K); if(tt<1) continue; int ex=e.ex+tt-1; if(ex>EXMAX) continue; 
            bool g=true; for(int i=0;i<d;i++) if(t[i]>1){ int u=pc(E&cls[chosen[i]]); if(exArr[i]+u-1>EXMAX){g=false;break;} }
            if(g) L2.push_back({e.k,ex}); }
        rec(d+1,L2, was0? p:-1, was0? c.k+1:0);
        c1=o1;c2=o2; for(int i=0;i<d;i++) exArr[i]-=t[i]-1;
    }
}
void onalarm(int){ printf("TIMEOUT nodes=%lld sols=%lld\n",nodes,sols); for(int d=2;d<=N;d++) printf("d%d:%lld ",d,depthCnt[d]); printf("\n"); fflush(stdout); _exit(3);}
int main(int argc,char**argv){
    // usage: gen M N size1 size2 ...
    M=atoi(argv[1]); N=atoi(argv[2]); int E=0; for(int i=3;i<argc;i++){ int z=atoi(argv[i]); SZ.push_back(z); E+=z*(z-1)/2; }
    EXMAX=E-(N-1); assert(EXMAX>=0); assert(N*E==M*(M-1));
    np=0; for(int i=0;i<M;i++)for(int j=i+1;j<M;j++) pid[i][j]=pid[j][i]=np++;
    int lab[12]; gen(lab,0,0,SZ);
    fprintf(stderr,"classes %zu EXMAX %d\n",cls.size(),EXMAX);
    chosen[0]=0; exArr[0]=0; c1=cls[0]; c2=0;
    vector<Cand> L; for(size_t e=1;e<cls.size();e++){ int a=pc(cls[e]&cls[0]); if(a<1||a-1>EXMAX) continue; L.push_back({(int)e,a-1}); }
    rec(1,L,-1,0);
    printf("M=%d N=%d nodes=%lld solutions(with partition 0 fixed, unordered)=%lld\n",M,N,nodes,sols);
}
