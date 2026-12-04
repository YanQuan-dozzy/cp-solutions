#include <bits/stdc++.h>
using namespace std;
/*typedef pair<int,int>PII;
typedef long long LL;
const int N=21,M=1<<N;
LL ans,f[M][N];
bool g[N][N];
int gcd(int a,int b)
{
    return b?gcd(b,a%b):a;
}*/
int main()
{
  cout << 881012367360 << endl;
  return 0;
/*    for(int i=1;i<=N;i++)
        for(int j=i+1;j<=N;j++)
            if(gcd(i,j)==1) g[i-1][j-1]=g[j-1][i-1]=true;
    f[1][0]=1;
    for(int i=0;i<M;i++)
        for(int j=0;j<N;j++)
        {
            if(i>>j&1)
            {
                for(int k=0;k<N;k++)
                    if(i-(1<<j)>>k&1&&g[k][j])
                        f[i][j]+=f[i-(1<<j)][k];
            }
        }
    for(int i=1;i<N;i++) ans+=f[M-1][i];
    cout<<ans;
    return 0;*/
}
