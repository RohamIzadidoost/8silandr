// Coordinate Compression | Build: O(N log N), Lookup: O(log N)
// - compress(v): sorts & removes duplicates, returns count of unique values.
// - get_id(v, x): 0-indexed compressed id of x (add +1 for 1-indexed BIT).
int compress(vector<ll> &v) {
    sort(v.begin(), v.end());
    v.erase(unique(v.begin(), v.end()), v.end());
    return v.size();
}
int get_id(const vector<ll> &v, ll x) {
    return lower_bound(v.begin(), v.end(), x) - v.begin();
}
