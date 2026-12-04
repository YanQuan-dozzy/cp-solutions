#include <bits/stdc++.h>
using namespace std;
int main(){
    // LANQIAO：7 个字母，A 出现 2 次 -> 7!/2! = 2520
    long long f=1;
    for(int i=1;i<=7;i++) f*=i;
    printf("%lld\n", f/2);
    return 0;
}
