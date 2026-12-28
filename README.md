# f(4,3) = 10: no (4,3,11)-Armstrong code exists

Cyrus White (whiteshade15)

**Result.** There is no set C of words in {0,1,2,3}^11 such that
(i) two distinct words of C agree in at most 2 coordinates, and
(ii) every 2-subset T of the 11 coordinates is exactly the agreement set of some pair of distinct words of C.

In database terms: over domains of size 4, a relation whose minimal keys are exactly the 3-subsets of attributes has at most 10 attributes. With the known code of length 10 (one is in `code_4_3_10.txt`), this gives f(4,3) = 10.

**Context.** f(q,k) is the largest n for which a (q,k,n)-Armstrong code exists. Chee, Zhang and Zhang (arXiv:1906.06070, IEEE Trans. Inf. Theory 2015, Proposition 6) prove f(4,3) is 10 or 11 and leave the value open; they prove f(q,3) = 3q-1 for all q >= 5 except possibly q = 14, 16, 20, and f(3,3) = 7. So q = 3 and q = 4 are both below 3q-1. The question is listed as open in the Boundless Research catalogue (CS-E-DB-0065, 28 December 2026).

The proof is a short counting reduction followed by an exhaustive computer search.

## Reduction

Let C be a (4,3,11)-Armstrong code with m words, and let s be the number of triples (pair of words, coordinate where they agree).

1. A pair of words has one agreement set, so the 55 subsets T need 55 different pairs: m(m-1)/2 >= 55, hence m >= 11.
2. By (i), s <= m(m-1). In a column where the four symbols occur a1, a2, a3, a4 times (zeros allowed), the number of agreeing pairs is the sum of ai(ai-1)/2, which is at least m(m-4)/8 by convexity. So 11 m(m-4)/8 <= m(m-1), which gives m <= 12.
3. For m = 12 the minimum per column is 12, reached only by (3,3,3,3), and 11 x 12 = 132 = m(m-1). For m = 11 the minimum per column is 10, reached only by (3,3,3,2), and 11 x 10 = 110 = m(m-1). In both cases every column has that shape and every pair of words agrees in exactly 2 coordinates.
4. Read the words as points and each column as a partition of the points (points with the same symbol). Then:
   - m = 12: 11 partitions of 12 points into 4 triples, every pair of points together in exactly 2 partitions, and any two partitions have a common pair (by (ii)).
   - m = 11: 11 partitions of 11 points into 3 triples and 1 pair, every pair of points together in exactly 2 partitions, and any two partitions have exactly one common pair (55 pairs of points for 55 pairs of partitions).

   Conversely such a family gives a code. In the language of the source paper these are an extorthogonal double cover of K12 by 4K3 and an orthogonal double cover of K11 by 3K3 + K2.
5. Pruning rule. A partition P has E pairs (12 or 10). Each is covered exactly once more, by one of the 10 other partitions, and each of those shares at least one pair with P. So the sum over the other partitions Q of (|P and Q| - 1) equals E - 10: it is 2 for m = 12 and 0 for m = 11. In particular no partition is repeated.
6. Symmetry. Relabel the points so that partition 0 is {0,1,2},{3,4,5},{6,7,8},{9,10,11} (or {9,10} for m = 11). The pair {0,1} lies in exactly one other partition; a permutation fixing partition 0 and the pair {0,1} moves the third point of its block there to 2 or 3 (m = 12), or to 3, 9 or no third point (m = 11).

## Computation

| Words | Program | Nodes | Solutions | Time |
|---|---|---|---|---|
| 11 | `src/bt2.cpp -DM=11` | 2,758,008 | 0 | 9 s |
| 11 | `src/gen.cpp` (no step 6) | 8,727,433 | 0 | 18 s |
| 11 | `review/rv.cpp` | 165,686 | 0 | 1 s |
| 12 | `src/bt2.cpp -DM=12` | 1,003,319,236 | 0 | 13 min on 4 cores |
| 12 | `review/rv.cpp` | 2,799,736 | 0 | 9 s |
| 12 | `review/rv.cpp -allp1` (no step 6) | 11,888,825 | 0 | |
| 12 | `review/rv.cpp -noexcess` (no step 5, no step 6) | 773,189,754 | 0 | |

`bt2.cpp` and `gen.cpp` choose partitions one at a time, keep the list of partitions still compatible, and branch on the pair of points with the fewest candidates. `rv.cpp` was written separately by the reviewer, before reading the first program.

Controls (same programs, other parameters; `gen.cpp`, `rv.cpp` and the naive counter `src/naive.py` agree where run):

- 7 points, shape (3,3,1), 7 partitions: 12 families containing partition 0. This is the known (3,3,7) code.
- 10 points, shape (4,2,2,2), 10 partitions: 1152 families. The first one is `code_4_3_10.txt`, checked against the definition by `review/check.py`.
- 9 points, shape (3,3,3), 8 partitions: 0, as stated in the source paper (this is f(3,3) <= 7).
- 7 points, shape (4,2,1), 6 partitions: 12; 9 points, shape (4,3,1,1), 8 partitions: 360 (both use the "at least one common pair" rule with slack 2, like the 12-word case).
- Mutation: for 12 words without the common-pair condition, `rv.cpp` finds a family after 16,573 nodes (`logs/mut12_min0.out`): 12 words pairwise agreeing in exactly 2 coordinates, with 13 subsets T missing. So the search does reach full depth, and it is the common-pair condition that fails.

## Reproduce

`sh run_checks.sh` (g++ and python3; about 15 minutes on 4 cores). Expected: `counting.py` prints `n = 11 : feasible m = [11, 12]`, the length-10 code prints `ARMSTRONG CODE: YES`, and every search line reports 0 solutions. Our outputs are in `logs/`. The searches are deterministic; there is no random seed.

## Limits

- Every run depends on the reduction above (steps 1 to 4). It is short and the reviewer rederived it, but it is the single point of failure. A direct SAT encoding of the definition gave no answer in the time we allowed, so there is no confirmation that avoids the reduction.
- For 11 words, every completed run uses the pruning rule of step 5. For 12 words the `-noexcess` run does not.
- Both programs use the same branching heuristic, coded independently.
- Novelty: we searched arXiv, OpenAlex (papers citing the source paper) and the web on 28 December 2026 and found no determination of f(4,3). Of Alexandrova, Boyvalenkov and Sali, "New lower and upper bounds on Armstrong codes" (ACCT 2020), we could read only the abstract, which does not mention f(4,3). This does not prove novelty.
- The result has not been refereed. The lower bound f(4,3) >= 10 is due to the source paper (via Ganter and Gronau); the upper bound f(4,3) <= 11 is due to Katona et al. and is cited, not reproved here (`review/counting.py` only checks that the same counting leaves no possible number of words for n = 12, 13, 14).

This work was done with an AI assistant (Claude, Anthropic): choice of method, proof, programs, and a review by a second AI agent with separate programs.
