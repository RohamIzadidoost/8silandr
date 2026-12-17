# extra/

Snippets that are **not** in the notebook PDF because a tidier version of the
same thing is in `cpp/`. Kept here for reference only.

| file | replaced by (in cpp/) |
|---|---|
| iterative_segment.cpp | segtree_variants.cpp (same code) |
| lca.cpp | lca_binary_lifting.cpp |
| tarjan_bridges.cpp | bridges.cpp (also has biconnected components) |
| eularian tour.cpp | eulerian_path.cpp |
| dinitz.cpp | dinic.cpp |
| mcmf.cpp | mcmf_johnson.cpp |
| MMbipartiteWeightless.cpp | matching.cpp (Hopcroft-Karp) |
| centroid_decomp.cpp | centroid.cpp |
| ntt.cpp | fft.cpp (conv + convMod) |
| closest_pair.cpp | convex.cpp (closestPair) |
| min_enclosing_circle.cpp | circles.cpp (mec) |
| convexhull.cpp | convex.cpp (convexHull) |
| lib.cpp | geometry.cpp + convex.cpp + circles.cpp (one Point<T> type) |
| Geo.cpp | geometry.cpp (Point, segInter, angleLess) |
| Geometry.cpp | geometry.cpp (polygonArea2, inPolygon, formula notes) |
| geo2.cpp | geometry.cpp / convex.cpp / circles.cpp |
| convex_hull.cpp | convex.cpp (convexHull, extrVertex) |
| circle.cpp | circles.cpp (circleInter, circleInterArea) |
| circle-line.cpp | circles.cpp (circleLine) |
| point in circle.cpp | circles.cpp (inCircle, exact __int128) |

Also removed from bundles: Floyd / Bellman-Ford / Kruskal from graph_basics.cpp
(-> floyd_warshall.cpp, bellman_ford.cpp, kruskal_mst.cpp) and the sparse table /
sqrt parts of segtree_variants.cpp (-> sparse_table.cpp, sqrt_decom.cpp);
see git history for the old text.

## Removed by the team (not needed in the notebook)

hashmap.cpp, coordinate_compression.cpp, dsu.cpp,
segment_struct.cpp, lazy_segtree.cpp, dynamic_segtree.cpp, fenwick_bit.cpp,
kruskal_mst.cpp, topo_sort.cpp, dijkstra.cpp, grid_bfs.cpp, scc.cpp,
dsu_on_tree.cpp, knapsack_binary_splitting.cpp, Count_graphts.cpp
(its Pruefer part lives on as cpp/prufer.cpp; graph counting, Matrix-Tree,
BEST and LGV notes are still in extra/Count_graphts.cpp).

## Removed for now (theory not learned yet)

miller_rabin.cpp (Miller-Rabin, Pollard Rho), modmath.cpp (Phi, BSGS,
mod sqrt, Lucas, Berlekamp-Massey), sam.cpp (suffix automaton,
palindromic tree). The SAM that was appended to SuffixArray.cpp is
in git history.
fft_usecases.cpp (any-mod conv, big-int multiply, wildcard matching, poly
inverse) and ntt_poly_product.cpp: fft.cpp (the team's own FFT + NTT) is
enough for now. The FFT-applications text from fwht.cpp is in git history.
delaunay.cpp (Bowyer-Watson), burnside.cpp (Burnside / Polya),
bulldozer.cpp (rotating sweep line): rarely needed, cut for space.
catalan.cpp: removed by the team.
