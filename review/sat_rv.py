#!/usr/bin/env python3
# Independent SAT encoding straight from the DEFINITION (does not use the author's reduction A).
# usage: sat_rv.py q n m [solver]
# Is there a set of m words in {0..q-1}^n with (i) any two distinct words agree in <= 2 coords,
# (ii) every 2-subset T of coords is the exact agreement set of some pair of words?   (k=3)
# Symmetry breaking (both are renamings of symbols inside one column, which preserve (i),(ii)):
#   - word 0 is 00...0
#   - in every column symbols appear in order of first use (word i uses symbol s>0 only if an earlier word uses s-1)
import sys, itertools, time
from pysat.solvers import Solver
from pysat.card import CardEnc, EncType
q, n, m = map(int, sys.argv[1:4]); sname = sys.argv[4] if len(sys.argv) > 4 else "cadical153"
nv = 0
def new():
    global nv; nv += 1; return nv
x = [[[new() for s in range(q)] for c in range(n)] for w in range(m)]
cl = []
for w in range(m):
    for c in range(n):
        cl.append(x[w][c][:])
        for s, t in itertools.combinations(range(q), 2): cl.append([-x[w][c][s], -x[w][c][t]])
for c in range(n): cl.append([x[0][c][0]])
for w in range(1, m):
    for c in range(n):
        for s in range(1, q):
            cl.append([-x[w][c][s]] + [x[u][c][s - 1] for u in range(w)])
e = {}
for i, j in itertools.combinations(range(m), 2):
    for c in range(n):
        v = new(); e[i, j, c] = v
        for s in range(q):
            cl.append([-x[i][c][s], -x[j][c][s], v])      # same symbol -> e
            cl.append([-v, -x[i][c][s], x[j][c][s]])      # e and i has s -> j has s
    enc = CardEnc.atmost(lits=[e[i, j, c] for c in range(n)], bound=2, top_id=nv, encoding=EncType.seqcounter)
    nv = max(nv, enc.nv); cl.extend(enc.clauses)
for c1, c2 in itertools.combinations(range(n), 2):
    ys = []
    for i, j in itertools.combinations(range(m), 2):
        y = new(); ys.append(y); cl.append([-y, e[i, j, c1]]); cl.append([-y, e[i, j, c2]])
    cl.append(ys)
t = time.time()
with Solver(name=sname, bootstrap_with=cl) as S:
    r = S.solve()
    print(f"q={q} n={n} m={m} solver={sname} vars={nv} clauses={len(cl)} result={'SAT' if r else 'UNSAT'} time={time.time()-t:.1f}s", flush=True)
    if r:
        mod = set(l for l in S.get_model() if l > 0)
        print("FIRST SOLUTION (SAT model) words:")
        for w in range(m): print("".join(str(next(s for s in range(q) if x[w][c][s] in mod)) for c in range(n)))
