// Bounded Knapsack via Binary Splitting | O(W * sum(log k[i]))
// - Item i: weight w[i], value v[i], available copies k[i]; capacity W.
// - Returns max total value with total weight <= W.
ll bounded_knapsack(int W, const vector<int> &w, const vector<ll> &v, const vector<int> &k) {
    vector<ll> dp(W + 1, 0);
    for (int i = 0; i < (int)w.size(); i++) {
        int rem = k[i];
        for (int cnt = 1; rem > 0; cnt <<= 1) {
            int take = min(cnt, rem);
            rem -= take;
            ll wt = 1LL * take * w[i], val = 1LL * take * v[i];
            if (wt > W) continue;
            for (int j = W; j >= wt; j--)
                dp[j] = max(dp[j], dp[j - wt] + val);
        }
    }
    return *max_element(dp.begin(), dp.end());
}
