/* WRONG ANSWER
 - Multi-test: reset globals/arrays (up to n, not N).
 - Overflow: int * int, 1 << 40 (use 1LL), sums, ans.
 - Edge cases: n = 1, all equal, max values, negatives.
 - Off-by-one, 0/1-indexed mix, < vs <=.
 - Mod: (a - b) % m can be < 0; reduce after each *.
 - Re-read the statement: output format, the -1 case,
   "any" vs "lexicographically smallest", which modulo.
 - Doubles: eps compare, enough digits (%.9f), -0.000.
 - Wrong variable (i/j, n/m), uninitialized value.
 - Greedy? Try to break it with a brute force on small
   random tests before resubmitting.
 TIME LIMIT
 - '\n' not endl; fast io; pass vectors by reference.
 - map/set -> sorted vector + lower_bound, or arrays.
 - Loop that makes no progress on some input?
 - Memset of a big array per test case.
 RUNTIME ERROR / MLE
 - Array size (segtree 4N), index -1, empty .back().
 - Deep recursion (path of 1e6 nodes) -> iterative.
 - Division by zero; int a[1e7] of ll = 80 MB.
 COMPLEXITY (about 1e8 simple ops per second)
   n <= 11: n!      n <= 20: 2^n n    n <= 500: n^3
   n <= 5000: n^2   n <= 1e5: n sqrt n
   n <= 1e6: n log n   n <= 1e8: n   larger: log n, O(1)

 COMBINATORICS
 - Stars and bars: x1 + .. + xk = n, xi >= 0:
   C(n + k - 1, k - 1)   (xi >= 1: C(n - 1, k - 1)).
 - Hockey stick: sum_{i=r..n} C(i, r) = C(n + 1, r + 1).
 - Vandermonde: sum_i C(a, i) C(b, k - i) = C(a + b, k).
 - Derangements: D(n) = (n - 1)(D(n - 1) + D(n - 2)),
   D(0) = 1, D(1) = 0;  D(n) ~ n! / e.
 - Stirling 2nd (n items into k non-empty sets):
   S(n, k) = k S(n - 1, k) + S(n - 1, k - 1).
   Bell(n) = sum_k S(n, k).  Surjections: k! S(n, k).
 - Inclusion-exclusion: |union| = sum over non-empty
   subsets T of (-1)^(|T|+1) |intersection of T|.
 - Expected value is linear (even for dependent vars).
 SUMS
 - sum i = n(n+1)/2, sum i^2 = n(n+1)(2n+1)/6,
   sum i^3 = (n(n+1)/2)^2.
 - sum_{i=0..n} r^i = (r^(n+1) - 1) / (r - 1).
 - sum_{d | n} phi(d) = n.   sum_{i<=n} n / i ~ n ln n.
 GRAPHS
 - Tree: n - 1 edges, unique path. Bipartite <=> no
   odd cycle. Euler (connected planar): V - E + F = 2,
   E <= 3V - 6.
 - Dilworth: min chains covering a poset = max antichain.
 - Handshake: sum of degrees = 2E (odd-degree count is
   even).
 PRIMES
 - 1e9 + 7, 1e9 + 9, 998244353 = 119 * 2^23 + 1,
   2^61 - 1 (prime), 1e18 + 3 (prime).
 - pi(n) ~ n / ln n; gap between primes <= 1e18 is
   < 1500 (just scan up from any x).
 NUMBERS
 - int < 2.1e9, ll < 9.2e18. __builtin_mul_overflow(a,
   b, &c) is true on overflow. __int128: print by hand.
 - Integer sqrt: r = sqrtl(x); then fix with
   while (r * r > x) r--; while ((r+1)*(r+1) <= x) r++;
*/
