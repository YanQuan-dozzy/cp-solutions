#include<bits/stdc++.h>
using namespace std;
#define int long long
int n,ans=0;

int getArea(vector<pair<int,int>> v){
    int area=0;
    for(int i=0;i<n-2;i++){
        pair<int,int> a=v[i];
        pair<int,int> b=v[i+1];
        area+=a.first*b.second-b.first*a.second;//注意对应
    }
    return abs(area);
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    cin>>n;
    vector<pair<int,int>> v;
    for(int i=1;i<=n;i++){
        int x,y;
        cin>>x>>y;
        v.push_back({x,y});
    }
    for(int i=0;i<n-1;i++){//枚举不要的点
        for(int j=i+1;j<n;j++){
            vector<pair<int,int>> choi;
            for(int k=0;k<n;k++){
                if(k==i||k==j) continue;//如果是这俩个点，则忽略
                choi.push_back({v[k].first,v[k].second});
            }
            choi.push_back({choi[0].first,choi[0].second});//思考这里为什么又要加一次
            ans=max(ans,getArea(choi));
        }
    }
    cout<<ans;
    return 0;
}
