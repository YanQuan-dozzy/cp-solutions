#include <bits/stdc++.h>
#define il inline

using namespace std;
using ll = long long;
using ull = unsigned long long;

const ll N = 1e5 + 5, mod = 1e9+7, inf = 2e18;
const double esp=1e-4;
double PI=3.1415926;

bool cmp(string a,string b){
    return a.size()==b.size()?a<b:a.size()<b.size();
}

il void solve(){
    // freopen("words.txt","r",stdin);
    // freopen("data.out","w",stdout);
    // string s;
    // vector<string>a;
    // map<string,bool>all;
    // while(cin>>s){
        
    //     if(all[s])continue;
    //     all[s]=true;
    //     a.push_back(s);

    // }
    // sort(a.begin(),a.end(),cmp);
    // //for(auto s:a)cout<<s<<'\n';

    // map<string,bool>mp;
    // map<string,bool>mpp;
    // for(auto s:a){
    //     if(s.size()==1)mp[s]=true;
    //     else{
    //         string temp=s.substr(0,s.size()-1);
    //         sort(temp.begin(),temp.end());
    //         if(mp.count(temp)){
    //             mpp[s]=true;
    //             sort(s.begin(),s.end());
    //             mp[s]=true;
    //         }
    //     }
    // }
    // int len=0;
    // string ans="";
    // for(auto [s,y]:mpp){
    //     if(len<s.size()){
    //         ans=s;
    //         len=s.size();
    //     }
    // }
    // cout<<ans;
    cout<<"afplcu";
}

int main() {
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    
    int t = 1;

    //cin >> t;
    
    while (t--) {

        solve();

    }

    return 0;
}
