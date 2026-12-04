#include <iostream>
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
struct fuc{bool operator()(pair<ll, int> p1, pair<ll, int> p2){
    return p1.first > p2.first;
  }
};

//改进版bfs
vector<vector<ll>> a[100005];
int n, m, s, t;
int u, v;
ll g, r, d;
int vis[100005];
int main()
{
  cin >> n >> m >> s >> t;
  for(int i = 0; i < m; i++){
    cin >> u >> v >> g >> r >> d;
    a[u].push_back({v, g, r, d, 0});
    a[v].push_back({u, g, r, d, 1});
  }
  memset(vis, 0, sizeof(vis));
  bool tag = false;
  ll tim = 0, clu = 0;
  ll pre, anst, yu;
  int ind = 0;
  priority_queue<pair<ll, int>, vector<pair<ll, int>>, fuc> q;
  q.push(make_pair(0, s));
  while(!q.empty()){
    pair<ll, int> pa = q.top();
    q.pop();
    tim = pa.first; ind = pa.second;
    if(ind == t) {//到达
      tag = true;
      cout << tim << endl;
      break;
    }
    if(vis[ind] == 1) continue;
    vis[ind] = 1;
    for(int i = 0; i < a[ind].size(); i++){//bfs
      clu = (ll)a[ind][i][1] + a[ind][i][2] + 2 * a[ind][i][3];//时间
      pre = tim - tim % clu;
      yu = tim % clu;
      anst = 0;
      if(a[ind][i][4] == 0){
        anst = (yu < a[ind][i][1]) ? tim + a[ind][i][3] : pre + clu + a[ind][i][3];
      }else{//逆行
        if(yu < (clu - a[ind][i][3]) && yu > (a[ind][i][1] + a[ind][i][3])){//直行
          anst = tim + a[ind][i][3];
        }else{//等灯
          anst = pre + a[ind][i][1] + a[ind][i][3] + (yu > (clu - a[ind][i][3]) ? clu : 0) + a[ind][i][3];
        }
      }
      q.push(make_pair(anst, (int)a[ind][i][0]));
    }
  }
  if(!tag)
  cout << -1 << endl;
  return 0;
}
