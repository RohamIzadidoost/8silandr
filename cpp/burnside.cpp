=== BURNSIDE'S LEMMA & POLYA ENUMERATION ===
[EXPLANATION]
Burnside's Lemma counts distinct objects under a symmetry group G. The number of orbits (distinct colorings) is the average number of fixed points: 
|Orbits| = (1/|G|) * sum_{g in G} (fixed_points(g)).
Pólya Enumeration Theorem (PET) states that for colorings with 'm' colors, fixed_points(g) = m^c(g), where c(g) is the number of disjoint cycles in the permutation g.
[USE CASES]
- Counting distinct necklaces/bracelets (rotations/reflections).
- Counting distinct colorings of a cube, grid, or graph under symmetry.
- Any "number of ways to color X such that rotations/flips are the same" problem.
[SOLVING STRATEGY]
1. Identify the size of the symmetry group |G|.
2. For each symmetry g, determine the number of cycles c(g) it induces on the elements.
3. For rotation by k in a set of N elements: c(g) = gcd(k, N).
4. For reflections in a regular N-gon:
   - N is odd: N axes through a vertex and midpoint of opposite edge, each has (N+1)/2 cycles.
   - N is even: N/2 axes through opposite vertices (N/2 + 1 cycles) and N/2 axes through midpoints (N/2 cycles).
5. Result = (sum(m^c(g)) * inv(|G|)) % MOD.