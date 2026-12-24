# Erdős #367: exact records of the 2-full part of k consecutive integers, n ≤ 10^10

B_2(m) is the 2-full (powerful) part of m: the product of the prime powers p^a ‖ m with a ≥ 2.
For k ≥ 2 let P_k(n) = B_2(n)·B_2(n+1)···B_2(n+k−1) and Q_k(n) = P_k(n)/n².
Erdős and Graham asked whether P_k(n) ≪ n^{2+o(1)} for each fixed k, or even ≪_k n². van Doorn showed that
≪_k n² fails for k ≥ 3. The n^{2+o(1)} form follows from abc.

**Result.** This is the complete list of records of Q_k(n) for k = 2..8 and 2 ≤ n ≤ 10^10. A record is an n with Q_k(n) > Q_k(n')
for every n' < n. Each record comes with its exact product P_k(n). The full list is in `results/e367_1e10.txt` (75 records).

- k = 2: no record after n = 8. So B_2(n)·B_2(n+1) ≤ (9/8)·n² for every n ≤ 10^10, with equality only at n = 8.
- k = 3: the last record is n = 2,239,277,040, Q = 12168.0000163 (exponent log P / log n = 2.437).
- k = 4: the last record is n = 3,538,941,119, Q = 285129.61. The highest exponent for n ≥ 10^6 is 2.655, at n = 63,101,375.
- k = 5, 6, 7: the last records sit at n = 63,101,373..63,101,375 (the window 63,101,375..63,101,379 = 5^3·19·163^2, 2^6·3^3·13·53^2, prime, 2·41^2·137^2, 3·11^3·15803 is rich in squares).
  The exponents are 3.055 (k=5) and 3.132 (k = 6, 7).
- k = 8: the last record is n = 4,478,554,080, Q = 2.109·10^10, exponent 3.070. The highest exponent for n ≥ 10^6 is 3.263, at n = 1,395,372.
- Record counts for k = 2..8: 3, 6, 11, 15, 12, 14, 14.

The data agree with P_k(n) = n^{2+o(1)}. For each k ≥ 4, the exponent of the records drifts down slowly as n grows. This is
numerical evidence, not a bound.

**Method** (`src/e367.c`)
- A segmented sieve over the multiples of p² for p ≤ √(10^10+8) gives B_2 on blocks.
- A sliding product over windows of length 2..8.
- Each block keeps its own running records. These are then filtered globally in order.
- Exact integer comparison (products < 2^128).
- The run to 10^10 takes about 10 minutes on 4 cores.

**Checks**
- `checks/brute367.py`: plain factorisation and Fractions. It gives the same records for every n ≤ 3·10^5.
- Blind reviewer (`checks/reviewer/`): a second Claude instance wrote its own program from the definition only, without seeing ours.
  - It uses a double-precision scan with a 1e-9 tie margin, then exact resolution with sympy and Fractions in `post.py`.
  - Its own brute force agrees up to 2·10^6. It also tested merging across block edges.
  - It reproduces exactly the same 71 records (n and P) up to 10^9, and the same 75 records up to 10^10
    (`results/reviewer_records_1e10.txt`).
- SHA-256 of `results/e367_1e10.txt`: 0ccba0bc0766b68a7c3244e9fd33a5a9972e7788f79c88e20c3f591eef74e29a

**Previous work seen** (24/12/2026)
- erdosproblemaday skipped #367 in July because of others' work on erdosproblems.com.
- Zenodo has theoretical lower bounds for k = 3 (n²(log n)² and n²(log n)²·log* n infinitely often, 1–3/12/2026).
- MathMining has no submission on #367.
- We found no published table of records.

AI: Claude (Anthropic, Opus, Claude Code) chose the problem, wrote and ran the program; another Claude instance reviewed it blind. No human referee.

## Second session (independent recheck, 24 Dec 2026)

A separate session, on another machine and without the authors' conversation:
- recomputed the exact product P_k(n) for all 75 records in `results/reviewer_records_1e10.txt` by plain trial-division factorisation: 0 mismatches;
- checked that the reviewer's 75 records (k, n) are exactly the ones in `results/e367_1e10.txt`, and that the SHA-256 above matches;
- reran `checks/brute367.py 20000`: the same 49 records as the main list for n ≤ 20000.

It did not rerun the sieve to 10^10. File note: of the blind reviewer's material, only its exact post-processing step (`checks/reviewer/post.py`) and its record lists are included here; its scanning program was not part of the package we received.
