ll h[maxn], pt[maxn]; const ll B = 911382323;   // random base < mod
void build(const string& s) {        // h[i] = hash of s[0..i-1]
	pt[0] = 1;
	for (int i = 0; i < (int)s.size(); i++)
		h[i + 1] = (h[i] * B + s[i]) % mod, pt[i + 1] = pt[i] * B % mod;
}
ll hsh(int l , int r){
	return (h[r] - h[l] * pt[r-l] % mod + mod) % mod ; 
}   // hash of s[l..r-1], 0-indexed
/* NOTES: equal substrings <=> hsh(l1, r1) == hsh(l2, r2) (w.h.p.).
   One mod 1e9+7 with ~1e6 comparisons can collide (birthday): use two
   mods (pair) or mod = 2^61-1 with __int128 multiplication.
   Compare substrings lexicographically: binary search the LCP with hsh.
   Palindrome check: build on s and on reversed s. */
