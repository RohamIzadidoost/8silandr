//lis: longest STRICTLY increasing subsequence, O(n log n)
int find_lis(vector<int> a) {
  vector<int> dp;          // dp[k] = smallest tail of an increasing subseq of length k+1
  for (int i: a) {
    int pos = lower_bound(dp.begin(), dp.end(), i) - dp.begin();
    if (pos == dp.size()) dp.pb(i);
    else dp[pos] = i;
  }
  return dp.size();
}
// Non-decreasing: upper_bound. Recover the sequence: store for each i the
// index at dp[pos] (and parent = index at dp[pos-1]), then walk back.
