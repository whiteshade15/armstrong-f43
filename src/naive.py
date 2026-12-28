# naive independent counter: families of N partitions of M points with given part sizes, containing the
# lexicographically first partition, every pair covered exactly twice, any two partitions sharing >=1 pair.
import sys, itertools
M=int(sys.argv[1]); N=int(sys.argv[2]); SZ=sorted(map(int,sys.argv[3:]))
def parts(rem,sizes):
    if not rem: yield []; return
    a=rem[0]
    for s in set(sizes):
        s2=list(sizes); s2.remove(s)
        for rest in itertools.combinations(rem[1:],s-1):
            blk=(a,)+rest; r=[x for x in rem if x not in blk]
            for p in parts(r,s2): yield [blk]+p
P=[frozenset(pr for b in p for pr in itertools.combinations(b,2)) for p in parts(list(range(M)),SZ)]
first=frozenset(pr for b in [tuple(range(sum(sorted(SZ,reverse=True)[:i]),sum(sorted(SZ,reverse=True)[:i+1]))) for i in range(len(SZ))] for pr in itertools.combinations(b,2))
allp=list(itertools.combinations(range(M),2)); cnt=0
def rec(ch,start,cov):
    global cnt
    if len(ch)==N:
        if all(cov.get(p,0)==2 for p in allp): cnt+=1
        return
    for i in range(start,len(P)):
        K=P[i]
        if K==first: continue
        if any(cov.get(p,0)>=2 for p in K): continue
        if any(not(K&C) for C in ch): continue
        c2=dict(cov)
        for p in K: c2[p]=c2.get(p,0)+1
        rec(ch+[K],i+1,c2)
rec([first],0,{p:1 for p in first})
print(M,N,SZ,'partitions',len(P),'solutions',cnt)
