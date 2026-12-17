#include<ext/pb_ds/tree_policy.hpp>
#include<ext/pb_ds/assoc_container.hpp>
using namespace __gnu_pbds;
template <class T> using Tree = tree<T , null_type, less<T> , rb_tree_tag , tree_order_statistics_node_update>;
/* USAGE:
Tree<int> s; s.insert(x); s.erase(x);
s.order_of_key(x);      // # of elements < x
*s.find_by_order(k);    // k-th smallest, 0-indexed (s.end() if k >= size)
Multiset: Tree<pair<int,int>> with {value, unique id}; count of < x is
  order_of_key({x, -INF}). (less_equal<T> works but erase/find break.) */

