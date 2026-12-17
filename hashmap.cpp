using u64 = uint64_t;
// 1. Runtime random base selector
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
ll rand_base(ll lo, ll hi) { // pick lo > max alphabet/element value
    return uniform_int_distribution<ll>(lo, hi)(rng);
}
// 2. Anti-hack custom hash (integers and pairs)
struct chash {
    static u64 sm64(u64 x) {
        x += 0x9e3779b97f4a7c15ULL;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
        return x ^ (x >> 31);
    }
    static u64 h64(u64 x) {
        static const u64 R =
            chrono::steady_clock::now().time_since_epoch().count();
        return sm64(x + R);
    }
    size_t operator()(u64 x) const { return h64(x); }
    template <class A, class B>
    size_t operator()(const pair<A, B>& p) const {
        return h64(h64((u64)p.first) ^ ((u64)p.second * 0x9e3779b97f4a7c15ULL));
    }
};
// 3. Pre-reserved unordered_map helper
template <class K, class V>
unordered_map<K, V, chash> make_umap(size_t max_keys, float lf = 0.25f) {
    unordered_map<K, V, chash> mp;
    mp.max_load_factor(lf); // must come before reserve()
    mp.reserve(max_keys);
    return mp;
}
// auto mp = make_umap<pair<int,int>, int>(n);  also gp_hash_table<K, V, chash>
