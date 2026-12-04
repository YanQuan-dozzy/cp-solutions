#include <bits/stdc++.h>
using namespace std;
bool isv(char c){ return c=='a'||c=='e'||c=='i'||c=='o'||c=='u'; }
int main(){
    string s; cin>>s;
    vector<pair<char,int>> seg; // (是否元音, 长度)
    for(char c: s){
        int t=isv(c);
        if(!seg.empty() && seg.back().first==t) seg.back().second++;
        else seg.push_back({(char)t,1});
    }
    bool ok = seg.size()==4 && seg[0].first==0 && seg[1].first==1 && seg[2].first==0 && seg[3].first==1;
    printf("%s\n", ok?"yes":"no");
    return 0;
}
