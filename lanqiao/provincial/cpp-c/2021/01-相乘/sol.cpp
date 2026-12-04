#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 相乘：求 x 使 2021x ≡ 999999999 (mod 1e9+7)，即 x = 999999999 * 2021^{-1}
static ll power(ll a, ll e, ll mod) {
    ll r = 1 % mod;
    a %= mod;
    while (e) {
        if (e & 1) r = (__int128)r * a % mod;
        a = (__int128)a * a % mod;
        e >>= 1;
    }
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    const ll MOD = 1000000007;
    ll inv = power(2021, MOD - 2, MOD);
    ll x = (ll)((__int128)999999999 * inv % MOD);
    cout << x % MOD << '\n';
    return 0;
}
