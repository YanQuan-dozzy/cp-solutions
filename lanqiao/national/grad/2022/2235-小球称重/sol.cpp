#include <bits/stdc++.h>
using namespace std;
int n, m, ans, cnt, _min;
map<int, int> mp;
int main()
{
  // 请在此输入您的代码
  ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
  cin >> n >> m;
  while(m--){
    int k; cin >> k;
    vector<int> l, r;
    for(int i = 0; i < k; i++){
      int x; cin >> x;
      l.push_back(x);
    }
    for(int i = 0; i < k; i++){
      int x; cin >> x;
      r.push_back(x);
    }
    char flag; cin >> flag;
    if(flag == '='){
      for(int x : l) mp[x] = 1;
      for(int x : r) mp[x] = 1;
    }else if(flag == '>'){
      for(int x : r){
        if(mp[x] != 1) _min = min(_min, --mp[x]);
      }
    }else if(flag == '<'){
      for(int x : l){
        if(mp[x] != 1) _min = min(_min, --mp[x]);
      }
    }
  }
  for(map<int, int>::iterator it = mp.begin(); it != mp.end(); it++, cnt++){
    if(it->second == _min) ans++;
  }
  cout << (ans == 0 ? n - cnt : ans);
  return 0;
}
