#include <string>
#include <iostream>
#include <stdio.h>
using namespace std;
const int N = 205;
int x = 101,y = x,my = x,miy = x,mx = x,mix = x;
int g[N][N];bool vis[N][N];
int dx[] = {0,1,0,-1},dy[] = {1,0,-1,0};
void dfs(int x,int y){
    if(vis[x][y])return;
    g[x][y] = 2;vis[x][y] = 1;
    for(int i = 0;i < 4;i++){
        int nx = x + dx[i],ny = y + dy[i];
        if(nx >= mix && nx <= mx && ny >= miy && ny <= my && !vis[nx][ny])
            dfs(nx,ny);
    }
}
int main()
{
    int n;string s;cin >> n >> s;
    for(auto i : s){ 
        g[x][y] = 1;
        vis[x][y] = 1;
        for(int j = 0;j < 4;j++)vis[x + dx[j]][y + dy[j]] = 1;
        if(i == 'U')y++,my = max(y,my);
        if(i == 'D')y--,miy = min(y,miy);
        if(i == 'R')x++,mx = max(x,mx);
        if(i == 'L')x--,mix = min(x,mix);
    }
    g[x][y] = 1;
    vis[x][y] = 1;
    for(int j = 0;j < 4;j++)vis[x + dx[j]][y + dy[j]] = 1;
    miy--,mix--,my++,mx++;

    for(int i = my;i >= miy;i--)dfs(mx,i),dfs(mix,i);
    for(int j = mix;j <= mx;j++)dfs(j,my),dfs(j,miy);

    for(int i = my;i >= miy;i--){
        for(int j = mix;j <= mx;j++){
            putchar((!g[j][i]) ? '*' : ' ');
        }
        putchar('\n');
    }
    return 0;
}
