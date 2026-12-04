#include <bits/stdc++.h>
using namespace std;
int main(){
    long long len=0;
    for(int i=1;i<=2020;i++) len += to_string(i).size();
    printf("%lld\n", len);
    return 0;
}
