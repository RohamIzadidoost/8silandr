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
| closest_pair.cpp | geo2.cpp (closest_pair) |
| min_enclosing_circle.cpp | geo2.cpp (mec) |
| convexhull.cpp | convex_hull.cpp |

Also removed from bundles: Floyd / Bellman-Ford / Kruskal from graph_basics.cpp
(-> floyd_warshall.cpp, bellman_ford.cpp, kruskal_mst.cpp) and the sparse table /
sqrt parts of segtree_variants.cpp (-> sparse_table.cpp, sqrt_decom.cpp);
see git history for the old text.
