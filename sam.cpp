// Suffix automaton. <= 2n states. len = longest string in state,
// link = suffix link, cnt = endpos size (after propagation below).
struct SAM {
    vector<array<int, 26>> nx; vector<int> len, link; vector<ll> cnt; int last = 0;
    int newst(int l, int lk) {
        nx.push_back({}); nx.back().fill(-1);
        len.pb(l); link.pb(lk); cnt.pb(0); return len.size() - 1;
    }
    SAM() { newst(0, -1); }
    void extend(int c) {                  // c in [0, 26)
        int cur = newst(len[last] + 1, 0), p = last;
        cnt[cur] = 1;
        while (p != -1 && nx[p][c] == -1) nx[p][c] = cur, p = link[p];
        if (p != -1) {
            int q = nx[p][c];
            if (len[p] + 1 == len[q]) link[cur] = q;
            else {
                int cl = newst(len[p] + 1, link[q]);
                nx[cl] = nx[q];
                while (p != -1 && nx[p][c] == q) nx[p][c] = cl, p = link[p];
                link[q] = link[cur] = cl;
            }
        }
        last = cur;
    }
    void count_occ() {                    // cnt[v] = # occurrences of v's strings
        vector<int> ord(len.size()); iota(ord.begin(), ord.end(), 0);
        sort(ord.begin(), ord.end(), [&](int a, int b) { return len[a] > len[b]; });
        for (int v : ord) if (link[v] > 0) cnt[link[v]] += cnt[v];
    }
};
/* USAGE: SAM sa; for (char ch : s) sa.extend(ch - 'a');
   # distinct substrings = sum over v >= 1 of len[v] - len[link[v]].
   t is a substring <=> walking nx from 0 never hits -1; # occurrences = cnt
   of the reached state (after count_occ()).
   LCS(s, t): walk t; on missing edge follow link (cur = len[v]), else cur++.
   k-th substring: dp of # paths from each state over the DAG. */

// Palindromic tree (eertree). Node 0: root len -1, node 1: root len 0.
// Each other node = one distinct palindrome. nx[v][c] = 0 means none.
struct Eertree {
    vector<array<int, 26>> nx; vector<int> len, link; vector<ll> cnt;
    string s; int last = 1;
    int node(int l, int lk) { nx.push_back({}); len.pb(l); link.pb(lk); cnt.pb(0); return len.size() - 1; }
    Eertree() { node(-1, 0); node(0, 0); }
    int up(int v, int i) {                // longest suffix-pal of v extendable by s[i]
        while (i - len[v] - 1 < 0 || s[i - len[v] - 1] != s[i]) v = link[v];
        return v;
    }
    void add(char ch) {
        s += ch; int i = s.size() - 1, c = ch - 'a';
        int v = up(last, i);
        if (!nx[v][c]) {
            int lk = len[v] == -1 ? 1 : nx[up(link[v], i)][c];
            int w = node(len[v] + 2, lk);
            nx[v][c] = w;
        }
        last = nx[v][c]; cnt[last]++;
    }
    void count_occ() { for (int v = len.size() - 1; v >= 2; v--) cnt[link[v]] += cnt[v]; }
};
/* USAGE: Eertree t; for (char ch : s) t.add(ch);  # distinct palindromes = size - 2.
   After count_occ(): cnt[v] = # occurrences of palindrome v in s.
   # palindromes ending at i = depth of `last` in the link tree. */
