#include <bits/stdc++.h>
using namespace std;
int main(){
    // 长度 5、取值 1..10、非递减：C(10+5-1,5)=C(14,5)
    long long r=1;
    for(int i=0;i<5;i++) r = r*(14-i)/(i+1);
    printf("%lld\n", r);
    return 0;
}
