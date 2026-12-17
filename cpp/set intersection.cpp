// Sorted ranges -> sorted output (also set_union,
// set_difference, set_symmetric_difference, merge):
vector<int> a = {5, 10, 15, 20}, b = {10, 20, 30}, c;
set_intersection(a.begin(), a.end(), b.begin(), b.end(),
                 back_inserter(c));          // c = {10, 20}
