#pragma GCC optimize("O3,unroll-loops")
#include <bits/allocator.h>
#pragma GCC target("avx2,bmi,bmi2,popcnt,lzcnt") // no AVX2? drop
#include <bits/stdc++.h>
using namespace std;
typedef long long ll ;
#define pll pair<ll , ll >
#define X   first
#define Y   second
#define mp  make_pair
#define pii pair<int , int>
#define file_io freopen("input.txt", "r", stdin);freopen("output.txt", "w", stdout);
#define migmig ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
#define pb push_back
#define sz(x) ((int)(x).size())
#define all(x) (x).begin(), (x).end()
// BIG p : 1000000000000037 , 100000000003
ll poww(ll a , ll b , ll md){
    ll r = 1 ; a %= md ;
    for( ; b ; b >>= 1 , a = a * a % md) if(b & 1) r = r * a % md ;
    return r ;
}
const int maxn = 1000*100+5 ;
const ll inf = 9223372036854775807 ;
const ll INF = 1e16 ; // graph snippets (safe to add costs)
const ll mod = 1e9 + 7 ;
const int lg = 20 ;

int main()
{
	migmig ;

}









