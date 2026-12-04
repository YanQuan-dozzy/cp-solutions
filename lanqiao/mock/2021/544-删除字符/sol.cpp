#include <bits/stdc++.h>
using namespace std;
int main(){
    string s; int t;
    cin>>s>>t;
    string st;
    for(char c: s){
        while(t>0 && !st.empty() && st.back()>c){ st.pop_back(); t--; }
        st.push_back(c);
    }
    // 还有剩余删除次数就从末尾删
    while(t>0 && !st.empty()){ st.pop_back(); t--; }
    cout<<st<<endl;
    return 0;
}
