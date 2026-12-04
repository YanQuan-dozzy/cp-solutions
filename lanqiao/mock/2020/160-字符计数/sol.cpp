#include <bits/stdc++.h>
using namespace std;
int main(){
    string s; cin>>s;
    int v=0;
    for(char c: s) if(c=='a'||c=='e'||c=='i'||c=='o'||c=='u') v++;
    printf("%d\n%d\n", v, (int)s.size()-v);
    return 0;
}
