// Exhaustive search for (4,3,11)-Armstrong codes with M words (M=11 or 12), with forward checking.
// See README.md for the reduction. Partition 0 fixed to {012}{345}{678}{9,10(,11)};
// partition 1 contains the pair {0,1}, its companion x in {none,2,3,9} (stabiliser of partition 0 and {0,1}).
#include <bits/stdc++.h>
using namespace std;
typedef unsigned __int128 u128;
#ifndef M
#define M 12
#endif
const int N=11, EXMAX=(M==12?2:0);
int pid[12][12],np; vector<u128> cls; vector<vector<int>> parts;
static inline int pc(u128 x){return __builtin_popcountll((uint64_t)x)+__builtin_popcountll((uint64_t)(x>>64));}
void gen(int lab[],int used,int nparts,int usedPair){
    int a=-1; for(int i=0;i<M;i++) if(!(used>>i&1)){a=i;break;}
    if(a<0){ u128 m=0; for(int i=0;i<M;i++)for(int j=i+1;j<M;j++) if(lab[i]==lab[j]) m|=(u128)1<<pid[i][j];
        cls.push_back(m); parts.push_back(vector<int>(lab,lab+M)); return;}
    for(int b=a+1;b<M;b++) if(!(used>>b&1)){
        if(M==11 && !usedPair){ lab[a]=lab[b]=nparts; gen(lab,used|1<<a|1<<b,nparts+1,1); }
        for(int c=b+1;c<M;c++) if(!(used>>c&1)){ lab[a]=lab[b]=lab[c]=nparts; gen(lab,used|1<<a|1<<b|1<<c,nparts+1,usedPair);} }
}
u128 c1,c2; int chosen[N],exArr[N]; long long nodes=0,sols=0,depthCnt[N+1];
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
        int t[N]; bool ok=true; for(int i=0;i<d;i++){ t[i]=pc(K&cls[chosen[i]]); if(exArr[i]+t[i]-1>EXMAX){ok=false;break;} }
        if(!ok) continue;
        for(int i=0;i<d;i++) exArr[i]+=t[i]-1;
        u128 o1=c1,o2=c2; c2|=c1&K; c1|=K; chosen[d]=c.k; exArr[d]=c.ex;
        vector<Cand> L2; L2.reserve(L.size());
        for(auto&e:L){ if(e.k==c.k) continue; u128 E=cls[e.k]; if(E&c2) continue;
            int tt=pc(E&K); if(tt<1) continue; int ex=e.ex+tt-1; if(ex>EXMAX) continue; if(exArr[d]+tt-1>EXMAX) continue;
            bool g=true; for(int i=0;i<d;i++) if(t[i]>1){ int u=pc(E&cls[chosen[i]]); if(exArr[i]+u-1>EXMAX){g=false;break;} }
            if(g) L2.push_back({e.k,ex}); }
        rec(d+1,L2, was0? p:-1, was0? c.k+1:0);
        c1=o1;c2=o2; for(int i=0;i<d;i++) exArr[i]-=t[i]-1;
    }
}
void onalarm(int){ printf("TIMEOUT nodes=%lld sols=%lld\n",nodes,sols); for(int d=2;d<=N;d++) printf("d%d:%lld ",d,depthCnt[d]); printf("\n"); fflush(stdout); _exit(3);}
int main(int argc,char**argv){
    signal(SIGALRM,onalarm);
    int sel=argc>1?atoi(argv[1]):-1, mod=argc>2?atoi(argv[2]):1; if(argc>3) alarm(atoi(argv[3]));
    np=0; for(int i=0;i<M;i++)for(int j=i+1;j<M;j++) pid[i][j]=pid[j][i]=np++;
    int lab[12]; gen(lab,0,0,0);
    int k0=-1; for(size_t k=0;k<cls.size();k++){ bool ok=true; for(int i=0;i<M;i++) if(parts[k][i]!=i/3) ok=false; if(ok) k0=k; }
    assert(k0>=0 && (int)cls.size()==15400);
    int p=pid[0][1],cnt=0;
    for(size_t k=0;k<cls.size();k++){ u128 K=cls[k]; if(!((K>>p)&1)) continue; if((int)k==k0) continue;
        int t=pc(K&cls[k0]); if(t-1>EXMAX) continue;
        auto&Lb=parts[k]; int x=-1; for(int i=2;i<M;i++) if(Lb[i]==Lb[0]) x=i;
        if(!(x==-1||x==2||x==3||x==9)) continue;
        if(sel>=0 && (cnt++)%mod!=sel) continue;
        chosen[0]=k0; chosen[1]=k; exArr[0]=exArr[1]=t-1; c1=cls[k0]|K; c2=cls[k0]&K;
        vector<Cand> L;
        for(size_t e=0;e<cls.size();e++){ if((int)e==k0||e==k) continue; u128 E=cls[e]; if(E&c2) continue;
            int a=pc(E&cls[k0]),b=pc(E&K); if(a<1||b<1) continue; int ex=a+b-2; if(ex>EXMAX||exArr[0]+a-1>EXMAX||exArr[1]+b-1>EXMAX) continue;
            L.push_back({(int)e,ex}); }
        rec(2,L,-1,0);
    }
    printf("M=%d sel=%d/%d nodes=%lld solutions=%lld\n",M,sel,mod,nodes,sols);
    for(int d=2;d<=N;d++) printf("d%d:%lld ",d,depthCnt[d]); printf("\n");
}
