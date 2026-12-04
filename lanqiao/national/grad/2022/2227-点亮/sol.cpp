#include<iostream>
using namespace std;
const int N = 10;
int n,ans[N][N],xx[] = { 0,0,1,-1 },yy[] = { 1,-1,0,0 },vis[N][N];
char grid[N][N];
void dfs(int x, int y)
{
    if (y == n + 1) { dfs(x + 1, 1); return; }
    if (x == n + 1)
    {
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= n; j++)
            {
                if (grid[i][j] >= '0' && grid[i][j] <= '4' && ans[i][j] != 0)return;
                if (grid[i][j] == '.' && vis[i][j] == 0)return;
            }
        for (int i = 1; i <= n; i++)
        {
            for (int j = 1; j <= n; j++)
            {
                if (ans[i][j] != -1)cout << grid[i][j];
                else cout << 'O';
            }
            cout << endl;
        }
        exit(0);
    }
    if (grid[x][y] != '.'){dfs(x, y + 1);return;}
    dfs(x, y + 1);
    if (vis[x][y])return;
    for (int i = 0; i < 4; i++)
    {
        int tx = x + xx[i], ty = y + yy[i];
        if (tx<1 || ty<1 || tx>n || ty>n)continue;
        if (grid[tx][ty] >= '0' && grid[tx][ty] <= '4' && ans[tx][ty] == 0)return;
    }
    for (int i = 0; i < 4; i++)
    {
        int tx = x + xx[i], ty = y + yy[i];
        if (tx<1 || ty<1 || tx>n || ty>n)continue;
        if (grid[tx][ty] >= '0' && grid[tx][ty] <= '4')ans[tx][ty]--;
    }
    ans[x][y] = -1;
  for(int i = 0; i < 4; i++)
    for(int j = 0;;j++)
    {
      int tx = x + xx[i]*j,ty = y+yy[i]*j;
      if(grid[tx][ty]!='.')break;
      vis[tx][ty]++;
    }
    dfs(x, y + 1);
    ans[x][y] = 0;
  for(int i = 0; i < 4; i++)
    for(int j = 0;;j++)
    {
      int tx = x + xx[i]*j,ty = y+yy[i]*j;
      if(grid[tx][ty]!='.')break;
      vis[tx][ty]--;
    }
    for (int i = 0; i < 4; i++)
    {
        int tx = x + xx[i], ty = y + yy[i];
        if (tx<1 || ty<1 || tx>n || ty>n)continue;
        if (grid[tx][ty] >= '0' && grid[tx][ty] <= '4')ans[tx][ty]++;
    }
}
int main()
{
    cin >> n;
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++)
        {
            cin >> grid[i][j];
            if (grid[i][j] >= '0' && grid[i][j] <= '4')
                ans[i][j] = grid[i][j] - '0';
        }
    dfs(1, 1);
    return 0;
}
