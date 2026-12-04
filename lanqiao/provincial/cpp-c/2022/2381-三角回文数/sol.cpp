#include <bits/stdc++.h>
using namespace std;
bool pal(long long x){
    string s=to_string(x), t=s;
    reverse(t.begin(),t.end());
    return s==t;
}
int main(){
    long long k=1;
    while(true){
        long long v=k*(k+1)/2;
        if(v>20220514 && pal(v)){ printf("%lld\n", v); return 0; }
        k++;
        if(k>100000000) break;
    }
    return 0;
}
