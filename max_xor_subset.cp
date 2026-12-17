=== XOR BASIS ===
ll basis[64];
void insert(ll x) {
    for (int i = 62; i >= 0; i--) {
        if (!(x >> i)) continue;
        if (!basis[i]) { basis[i] = x; return; }
        x ^= basis[i];
    }
}

// Maximum XOR sum possible from any subset
ll max_xor() {
    ll res = 0;
    for (int i = 62; i >= 0; i--) 
        if ((res ^ basis[i]) > res) res ^= basis[i];
    return res;
}
/* NOTES: insert each number once (O(log C)). Basis size = rank;
   # distinct subset XORs = 2^rank.  x is representable iff reducing x
   by basis[62..0] (x = min(x, x ^ basis[i])) gives 0.
   Min XOR with x: res = x; for i 62..0: res = min(res, res ^ basis[i]).
   Range basis queries: keep (basis[i], position) and prefer newer. */
