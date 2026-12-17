[1. MODINT (MODULAR INTEGER)]
- Goal: Automatic modulo operations, prevention of negative results, and code clarity.
- Division: a / b ≡ a * b^(MOD-2) (mod MOD) [Fermat's Little Theorem, MOD must be prime].

template<int MOD> struct ModInt {
    int v;
    ModInt(long long _v = 0) { v = (_v % MOD + MOD) % MOD; }
    ModInt operator+(const ModInt& o) const { return ModInt(v + o.v); }
    ModInt operator-(const ModInt& o) const { return ModInt(v - o.v); }
    ModInt operator*(const ModInt& o) const { return ModInt(1LL * v * o.v); }
    ModInt pow(long long b) const {
        ModInt res(1), a = *this;
        for (; b; b >>= 1, a = a * a) if (b & 1) res = res * a;
        return res;
    }
    ModInt inv() const { return pow(MOD - 2); }
    ModInt operator/(const ModInt& o) const { return *this * o.inv(); }
    bool operator==(const ModInt& o) const { return v == o.v; }
};
using mint = ModInt<998244353>;

[2. BIGINT (BASE 10^9)]
- Goal: Handle numbers exceeding 128-bit limits. 
- Strategy: Store digits in groups of 10^9. This allows multiplication of 
  individual components to stay within 'long long' (10^18).

struct BigInt {
    static const int BASE = 1e9;
    vector<int> d;
    BigInt(long long v = 0) {
        if (v == 0) d.push_back(0);
        while (v > 0) { d.push_back(v % BASE); v /= BASE; }
    }
    void trim() { while (d.size() > 1 && d.back() == 0) d.pop_back(); }
    bool operator<(const BigInt& o) const {
        if (d.size() != o.d.size()) return d.size() < o.d.size();
        for (int i = d.size() - 1; i >= 0; i--)
            if (d[i] != o.d[i]) return d[i] < o.d[i];
        return false;
    }
    BigInt operator+(const BigInt& o) const {
        BigInt res = *this; int c = 0;
        for (int i = 0; i < max(res.d.size(), o.d.size()) || c; i++) {
            if (i == res.d.size()) res.d.push_back(0);
            res.d[i] += c + (i < o.d.size() ? o.d[i] : 0);
            c = res.d[i] >= BASE; if (c) res.d[i] -= BASE;
        }
        return res;
    }
    BigInt operator*(const BigInt& o) const {
        BigInt res; res.d.resize(d.size() + o.d.size(), 0);
        for (int i = 0; i < d.size(); i++) {
            long long c = 0;
            for (int j = 0; j < o.d.size() || c; j++) {
                long long cur = res.d[i+j] + d[i] * 1LL * (j<o.d.size()?o.d[j]:0) + c;
                res.d[i + j] = cur % BASE; c = cur / BASE;
            }
        }
        res.trim(); return res;
    }
    void print() {
        if (d.empty()) { printf("0\n"); return; }
        printf("%d", d.back());
        for (int i = d.size() - 2; i >= 0; i--) printf("%09d", d[i]);
        printf("\n");
    }
};

[3. PRO TIPS]
- Printing: Always use "%09d" for inner digits of BigInt to preserve leading zeros.
- Multiplication: For BigInts with >10,000 digits, use NTT for O(N log N).
- GCD/Mod: For BigInt modulo small int, use: res = (res * BASE + d[i]) % m.
- __int128: Use it as a middle ground for intermediate steps that exceed 10^18.
================================================================================