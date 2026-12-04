#include <bits/stdc++.h>
using namespace std;
int main(){
    string s; cin>>s;
    int len=s.size();
    int pad=10-len;
    int left=pad/2, right=pad/2;
    if(pad%2) left++;      // 无法正好居中时，前面多补一个等号
    cout << string(left,'=') << s << string(right,'=') << endl;
    return 0;
}
