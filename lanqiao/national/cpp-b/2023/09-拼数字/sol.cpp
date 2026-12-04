#include<bits/stdc++.h>
using namespace std;
const int mod=2023;
const int o=816;
const int O=o*2;
const int N=2e6+5;
const int M=O+5;
int n,m;
int sum=0;
int c[N];
set<int>s;
bitset<mod>f[3][mod+5];
bitset<mod>h[M];
bitset<mod>mask;
int g[M][mod+5];
int cnt=0;
int ans[N];
int main()
{
  memset(g,0x3f,sizeof(g));
    int a=1;
    for(int i=1;i<=O;i++)
    {
        c[i]=a;
        a=a*10%mod;
    }
    f[0][0][0]=1;
    for(int i=1,flg=1;i<=O;i++,flg=1-flg)
    {
        for(int j=0;j<O;j++)
        {
            f[flg][j]|=f[1-flg][j];
            if(j==0)continue;
            f[flg][j]|=(f[1-flg][j-1]<<c[i])|(f[1-flg][j-1]>>(mod-c[i]));

            mask=h[j]^f[flg][j];
            if(mask.count())
            {
                for(int k=0;k<mod;k++)
                {
                    if(g[j][k]==0x3f3f3f3f)
                    {
                        if(f[flg][j][k])
                        {
                            g[j][k]=i;
                        }
                    }
                }    
            }
            h[j]=f[flg][j];
        }
    }
    cin>>n>>m;
    swap(n,m);
    n+=m;
    a=1;
    
    int sum=0;
    for(int i=1;i<=n;i++)
    {
        sum=(sum+3*a)%mod;
        ans[i]=3;
        a=a*10%mod;
    }
    int st=0;
    while(m>=O)
    {
        m-=o;
        for(int i=st+1;i<=st+o;i++)
        {
            ans[i]=2;
        }
        st+=o;
    }
    while(m)
    {
        int t=g[m][sum];
        if(st+t>n)
        {
            cout<<-1;
            return 0;
        }
        ans[st+t]=2;
        sum=(sum-c[t]+mod)%mod;
        m--;
    }
    for(int i=n;i>=1;i--)
    {
        cout<<ans[i];
    }
    cout<<endl;
    cout<<endl;
    cout.flush();
    return 0;
}
