#include <bits/stdc++.h>
#define long long long
using namespace std;
const int N = 1e6 + 1;
vector<int> f(N, 1);

void init(){
  vector<int> primes;
  vector<bool> is_prime(N, true);
  f[0] = f[1] = f[2] = 0;
  for(int i = 2; i < N; i++){
    if(is_prime[i]) primes.push_back(i);
    for(int& p : primes){
      if(i * p > N)break;
      is_prime[i * p] = false;
      f[i * p] = f[p] + f[i];
      if(i % p == 0)break;
    }
  }
}

void solve(){
  int n; cin >> n;
  int k1 = 0, k2 = 0;
  for(int i = 0; i < n; i++){
    int t; cin >> t;
    if(f[t] % 2) k1++;
    else k2++;
  }
  if(k1 % 2 || k2 % 2) cout << 1 << '\n';
  else cout << 0 << '\n';
}

int main(){
  ios::sync_with_stdio(0);
  cin.tie(0); cout.tie(0);
  init();
  int t; cin >> t;
  while(t--)solve();
  return 0;
}
