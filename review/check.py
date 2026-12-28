#!/usr/bin/env python3
# Tiny independent checker on WORDS, straight from the definition.
# usage: check.py file q k   (words one per line, digits)   [reads words after a line starting with FIRST SOLUTION, or all digit lines]
# (q,k,n)-Armstrong code: (i) any two distinct words agree in <= k-1 coords
# (ii) every (k-1)-subset of coords is the exact agreement set of some pair of distinct words.
import sys, itertools
lines = [l.strip() for l in open(sys.argv[1])]
if any(l.startswith("FIRST SOLUTION") for l in lines):
    i = max(j for j, l in enumerate(lines) if l.startswith("FIRST SOLUTION"))
    lines = lines[i + 1:]
words = [l for l in lines if l and l.isdigit()]
q = int(sys.argv[2]); k = int(sys.argv[3])
n = len(words[0])
assert all(len(w) == n for w in words), "unequal lengths"
assert len(set(words)) == len(words), "repeated word"
assert all(int(ch) < q for w in words for ch in w), "symbol out of alphabet"
seen = set(); ok = True
for a, b in itertools.combinations(words, 2):
    ag = frozenset(i for i in range(n) if a[i] == b[i])
    if len(ag) > k - 1:
        ok = False; print("VIOLATION (i):", a, b, sorted(ag))
    if len(ag) == k - 1:
        seen.add(ag)
missing = [T for T in itertools.combinations(range(n), k - 1) if frozenset(T) not in seen]
print(f"words={len(words)} n={n} q={q} k={k} cond(i)={'OK' if ok else 'FAIL'} missing (k-1)-subsets={len(missing)}")
print("ARMSTRONG CODE: YES" if ok and not missing else "ARMSTRONG CODE: NO")
