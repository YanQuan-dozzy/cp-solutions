#include <bits/stdc++.h>
#define long long long
using namespace std;
unordered_map<int, unordered_set<int>> mp;
vector<bool> v;
vector<int> d;
queue<int> q;
int n, m;

void bfs(int x){
  set<int> uv;
  for (int i = 1; i <= n; i++)
    if (!v[i]) uv.insert(i);
  q.push(x);
  uv.erase(x);
  while(!q.empty()){
    int u = q.front(); q.pop();
    v[u] = true; d.push_back(u);
    vector<int> t;
    for(int o : uv)
      if(mp[u].find(o) == mp[u].end())
        t.push_back(o);
    for(int& i : t){
      q.push(i);
      uv.erase(i);
    }
  }
}

int main(){
  ios::sync_with_stdio(0);
  cin.tie(0); cout.tie(0);
  cin >> n >> m;
  v.resize(n + 1, false);
  while(m--){
    int a, b; cin >> a >> b;
    mp[a].insert(b);
    mp[b].insert(a);
  }
  vector<vector<int>> h;
  for(int i = 1; i <= n; i++){
    if(v[i])continue;
    d.clear();
    bfs(i);
    sort(d.begin(), d.end());
    h.push_back(d);
  }
  cout << h.size() << '\n';
  for(auto& p : h){
    cout << p.size() << ' ';
    for(int& x : p)cout << x << ' ';
    cout << '\n';
  }
  return 0;
}
