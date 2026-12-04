#include <bits/stdc++.h>
using namespace std;
int n;
double x[1005], y[1005], h[1005];
double dist_[1005];
bool vis[1005];
double w(int i,int j){
    double dx=x[i]-x[j], dy=y[i]-y[j], dh=h[i]-h[j];
    return sqrt(dx*dx+dy*dy) + dh*dh;
}
int main(){
    scanf("%d",&n);
    for(int i=0;i<n;i++) scanf("%lf %lf %lf",&x[i],&y[i],&h[i]);
    for(int i=0;i<n;i++) dist_[i]=1e18;
    dist_[0]=0;
    double ans=0;
    for(int it=0;it<n;it++){
        int u=-1;
        for(int i=0;i<n;i++) if(!vis[i] && (u==-1 || dist_[i]<dist_[u])) u=i;
        if(u==-1) break;
        vis[u]=true; ans+=dist_[u];
        for(int v=0;v<n;v++) if(!vis[v]){
            double d2=w(u,v);
            if(d2<dist_[v]) dist_[v]=d2;
        }
    }
    printf("%.2f\n",ans);
    return 0;
}
