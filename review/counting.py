# Counting argument of claim A, checked numerically (exact integers).
# s = number of (pair of words, coordinate where they agree).  (i) => s <= 2*C(m,2) = m(m-1).
# (ii) => at least C(n,2) pairs of words agree in exactly 2 coords => C(m,2) >= C(n,2) and s >= ... ;
# a column with m entries over q symbols has >= minag(m,q) agreeing pairs (balanced sizes; exact integer minimum by brute force below).
import itertools
def minag_formula(m,q=4):
    a,b=divmod(m,q); return b*(a+1)*a//2+(q-b)*a*(a-1)//2
def minag_brute(m,q=4):
    best=None;arg=[]
    for sizes in itertools.combinations_with_replacement(range(m+1),q):
        if sum(sizes)!=m: continue
        v=sum(x*(x-1)//2 for x in sizes)
        if best is None or v<best: best=v;arg=[sizes]
        elif v==best: arg.append(sizes)
    return best,arg
for m in range(1,41): assert minag_brute(m)[0]==minag_formula(m)
print("brute-force column minimum == balanced formula for m<=40")
for m in (11,12): print("m",m,"min agreements per column",minag_brute(m),"-> 11*min =",11*minag_brute(m)[0],"; m(m-1) =",m*(m-1))
for n in range(11,15):
    ok=[m for m in range(1,20001) if m*(m-1)>=n*(n-1) and n*minag_formula(m)<=m*(m-1)]
    print("n =",n,": feasible m (m<=20000) =",ok)
# for m>20000 with n=11: n*m(m-4)/8 > m(m-1) since 11(m-4) > 8(m-1) iff m>12 (convexity bound minag >= m(m-4)/8)
