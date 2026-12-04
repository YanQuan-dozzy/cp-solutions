#include<cstdio>
#include<cstring>
#include<algorithm>
#define LL long long
using namespace std;
    int n,s,t,len=0;
    LL ans=0;
    int last[1000010],size[1000010],msize[1000010],dis[1000010];
    LL sum[1000010];
    bool bz[1000010];
    struct node{int x,y,next;} a[2000010];
int SIZE,MIN,ROOT,tot;
void ins(int x,int y)
{
    a[++len]=(node){x,y,last[x]}; last[x]=len;
}
void find_root(int x,int fa)
{
    size[x]=1;
    msize[x]=0;
    for(int i=last[x];i;i=a[i].next)
    {
        int y=a[i].y;
        if(y==fa||bz[y]) continue;
        find_root(y,x);
        size[x]+=size[y];
        msize[x]=max(msize[x],size[y]);
    }
    msize[x]=max(msize[x],SIZE-size[x]);
    if(MIN>msize[x]) MIN=msize[x],ROOT=x;
}
void get_dis(int x,int fa,int z)
{
    dis[++tot]=z;
    for(int i=last[x];i;i=a[i].next)
    {
        int y=a[i].y;
        if(bz[y]||y==fa) continue;
        get_dis(y,x,z+1);
    }
}
void solve(int x,int z,int op,int m)
{
    tot=0;
    get_dis(x,0,z);
    sort(dis+1,dis+tot+1);
    for(int i=1;i<=tot;i++)
        sum[i]=sum[i-1]+dis[i];
    int tail=tot;
    for(int i=1;i<=tot;i++)
    {
        if(dis[i]>m) break;
        while(i<tail&&dis[i]+dis[tail]>m) tail--;
        if(i==tail) break;
        ans+=(LL)op*((sum[tail]-sum[i])+(LL)dis[i]*(tail-i));
    }
}
void dfs(int x)
{
    bz[x]=true;
    solve(x,0,1,t),solve(x,0,-1,s-1);
    for(int i=last[x];i;i=a[i].next)
    {
        int y=a[i].y;
        if(bz[y]) continue;
        solve(y,1,-1,t),solve(y,1,1,s-1);
        SIZE=size[y],MIN=SIZE,ROOT=0;
        find_root(y,0);
        dfs(ROOT);
    }
}
int main()
{
    int x;
    scanf("%d %d %d",&n,&s,&t);
    for(int i=1;i<n;i++)
    {
        scanf("%d",&x);
        ins(x,i+1),ins(i+1,x);
    }
    SIZE=n,MIN=n,ROOT=0;
    find_root(1,0);
    dfs(ROOT);
    printf("%lld",ans);
}
