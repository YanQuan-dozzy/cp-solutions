#include <bits/stdc++.h>
#ifndef DEBUG
#define debug(x);
#endif
using namespace std;
vector<pair<int, int>> dir = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}};
int main() {
  cin.tie(0)->sync_with_stdio(0);
  int n, ans = 0, cnt = 0;
  cin >> n;
  vector<vector<int>> land(n, vector<int>(n, 0)), gernal(3 * n, vector<int>(3 * n, 0)), white(n, vector<int>(n, 0)), temp(3 * n, vector<int>(3 * n, 0));
  for (auto &line : land) for (auto &x : line) cin >> x;
  for (int i = n; i < 2 * n; i ++) {
    for (int j = n; j < 2 * n; j ++) cin >> gernal[i][j];
  }
  auto turn = [&](vector<vector<int>> &land) {
    vector<vector<int>> turned(n, vector<int>(n, 0));
    for (int i = 0; i < n; i ++) {
      for (int j = 0; j < n; j ++) {
        turned[n - j - 1][i] = land[i][j];
      }
    }
    land = turned;
  };
  auto put = [&](int dx, int dy, vector<vector<int>> &ground) {
    for (int i = 0; i < n; i ++) {
      for (int j = 0; j < n; j ++) {
        gernal[i + dx][j + dy] = ground[i][j];
      }
    }
  };
  auto dfs = [&](auto &self, int x, int y) -> int {
    cnt ++;
    temp[x][y] = 1;
    for (auto [dx, dy] : dir) {
      int nx = x + dx, ny = y + dy;
      if (nx < 0 || nx >= 3 * n || ny < 0 || ny >= 3 * n) continue;
      if (gernal[nx][ny] == 0) continue;
      if (temp[nx][ny] == 1) continue;
      self(self, nx, ny);
    }
    return cnt;
  };
  auto bfs = [&]() {
    for (int i = 0; i < 3 * n; i ++) {
      for (int j = 0; j < 3 * n; j ++) {
        if (gernal[i][j] == 1 && temp[i][j] == 0) {
          ans = max(ans, dfs(dfs, i, j));
          cnt = 0;
        }
      }
    }
    debug(ans);
    debug(gernal);
    for (int i = 0; i < 3 * n; i ++) {
      for (int j = 0; j < 3 * n; j ++) {
        temp[i][j] = 0;
      }
    }
  };
  for (int t = 0; t < 4; t ++) {
    turn(land);
    debug(land);
    for (int i = 0, j = 0; i <= 2 * n; i ++) {
      debug(i);
      debug(j);
      put(i, j, land);
      bfs();
      put(i, j, white);
    }
    for (int i = 0, j = 2 * n; i <= 2 * n; i ++) {
      put(i, j, land);
      bfs();
      put(i, j, white);
    }
    for (int i = 0, j = 0; j <= 2 * n; j ++) {
      put(i, j, land);
      bfs();
      put(i, j, white);
    }
    for (int i = 2 * n, j = 0; j <= 2 * n; j ++) {
      put(i, j, land);
      bfs();
      put(i, j, white);
    }
  }
  cout << ans << endl;
}
