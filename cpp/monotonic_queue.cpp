// Monotonic Queue (Sliding Window Minimum) | O(1) amortized per op
// - Change `>` to `<` in add() for Sliding Window Maximum.
// - Usage: add(a[r]) when expanding right, rem(a[l]) when shrinking left, get() for min.
struct MinQueue {
    deque<ll> q;
    void add(ll x) {
        while (!q.empty() && q.back() > x) q.pop_back();
        q.push_back(x);
    }
    void rem(ll x) { if (!q.empty() && q.front() == x) q.pop_front(); }
    ll get() const { return q.front(); }
};
