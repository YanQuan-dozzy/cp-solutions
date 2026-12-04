#include <bits/stdc++.h>
using namespace std;
int main(){
    string s; cin>>s;
    for(char &c: s) c=(char)('a'+(c-'a'+3)%26);
    cout<<s<<endl;
    return 0;
}
