// Prefix function: pi[i] = longest proper prefix of s[0..i] that is
// also a suffix of it. O(n).
vector<int> prefix_function(const string& s) {
    int n = s.size();
    vector<int> pi(n);
    for (int i = 1; i < n; i++) {
        int j = pi[i - 1];
        while (j > 0 && s[i] != s[j]) j = pi[j - 1];
        if (s[i] == s[j]) j++;
        pi[i] = j;
    }
    return pi;
}
// All start positions of pat in txt. O(|pat| + |txt|).
vector<int> kmp_search(const string& pat, const string& txt) {
    vector<int> pi = prefix_function(pat), res;
    int m = pat.size();
    for (int i = 0, j = 0; i < (int)txt.size(); i++) {
        while (j > 0 && txt[i] != pat[j]) j = pi[j - 1];
        if (txt[i] == pat[j]) j++;
        if (j == m) res.push_back(i - m + 1), j = pi[j - 1];
    }
    return res;
}
// Smallest period of s: p = n - pi[n-1]; s is a full repetition iff n % p == 0.
// Automaton: nxt[i][c] = (s[i]==c) ? i+1 : (i ? nxt[pi[i-1]][c] : 0).
