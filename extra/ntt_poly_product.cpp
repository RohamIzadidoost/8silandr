// Product of many polynomials: always multiply the two SHORTEST first (priority queue)
// -> O(N log^2 N) total. WARNING: answer is taken mod 998244353 then % 1009, which is
// wrong if true coefficients exceed 998244353 (for mod 1009 use FFT: values < 1009^2 * len).
#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <queue>

using namespace std;

typedef long long ll;
const ll mod = 998244353;
const int MAXN = 1 << 19;

ll F[MAXN], G[MAXN], I[MAXN], rev[MAXN];

inline void fix(ll &x){
    if (x<0) x+=mod;
    if (x>=mod) x-=mod;
}

ll powmod(ll a, ll b){
    ll res=1;
    for (; b; b>>=1, a=a*a%mod) if (b&1) res=res*a%mod;
    return res;
}

void NTT(ll* F, int n, bool inv){
    int lg=0;
    while((1 << lg) < n) lg++;
    n = 1 << lg;
    
    for (int i=0; i<n; i++) rev[i]=(rev[i>>1]>>1) | ((i&1)<<(lg-1));
    for (int i=0; i<n; i++) if (i<rev[i]) swap(F[i], F[rev[i]]);
    for (int len=1; len<n; len<<=1){
        ll wn=powmod(3, (mod-1)/(2*len));
        if (inv) wn=powmod(wn, mod-2);
        for (int i=0; i<n; i+=2*len){
            ll w=1;
            for (int j=i; j<i+len; j++){
                ll x=F[j];
                ll y=(F[j+len]*w)%mod;
                F[j]=x+y; fix(F[j]);
                F[j+len]=x-y; fix(F[j+len]);
                w=w*wn%mod;
            }
        }
    }
    if (inv){
        ll invn=powmod(n, mod-2);
        for (int i=0; i<n; i++) F[i]=F[i]*invn%mod;
    }
}

struct Poly {
    vector<ll> a;
    bool operator>(const Poly& other) const {
        return a.size() > other.a.size();
    }
};

vector<ll> multiply(vector<ll>& A, vector<ll>& B) {
    int n = 1;
    int target = A.size() + B.size() - 1;
    while (n < target) n <<= 1;
    
    for (int i = 0; i < n; i++) F[i] = G[i] = 0;
    for (int i = 0; i < A.size(); i++) F[i] = A[i];
    for (int i = 0; i < B.size(); i++) G[i] = B[i];
    
    NTT(F, n, false);
    NTT(G, n, false);
    for (int i = 0; i < n; i++) F[i] = F[i] * G[i] % mod;
    NTT(F, n, true);
    
    vector<ll> res(target);
    for (int i = 0; i < target; i++) res[i] = F[i];
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, k;
    cin >> n >> m >> k;
    
    vector<int> cnt(m + 1, 0);
    for (int i = 0; i < n; i++) {
        int c;
        cin >> c;
        cnt[c]++;
    }

    priority_queue<Poly, vector<Poly>, greater<Poly>> pq;
    for (int i = 1; i <= m; i++) {
        if (cnt[i] > 0) {
            Poly p;
            p.a.assign(cnt[i] + 1, 1);
            pq.push(p);
        }
    }

    if (pq.empty()) {
        cout << (k == 0 ? 1 : 0) << endl;
        return 0;
    }

    while (pq.size() > 1) {
        Poly A = pq.top(); pq.pop();
        Poly B = pq.top(); pq.pop();
        Poly C;
        C.a = multiply(A.a, B.a);
        pq.push(C);
    }

    Poly res = pq.top();
    if (k < res.a.size()) {
        cout << res.a[k] % 1009 << endl;
    } else {
        cout << 0 << endl;
    }

    return 0;
}