#include<bits/stdc++.h>
using namespace std;
int n,m;
int a[1005];
unordered_map<int,int> q;
int main()
{
    scanf("%d",&n);
    for(int i=1;i<=n;i++)
    scanf("%d",&a[i]);
    scanf("%d",&m);
    int p,v;
    int flag=0;
    while(m--)
    {
        scanf("%d%d",&p,&v);
        a[p+1]=v;
        int ans=0;
        int sum=0;
        for(int d=0;d<=10000/(n-1);d++)
        {
            int cnt=0;
            for(int i=1;i<=n;i++)
            {
                sum=a[i]-i*d;
                q[sum]++;
                ans=max(q[sum],ans);
            }
            q.clear();
        }
        printf("%d ",n-ans);    
    }
    return 0; 
}
