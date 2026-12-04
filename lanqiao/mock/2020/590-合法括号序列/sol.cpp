#include <bits/stdc++.h>
using namespace std;
int main(){
    // 4 对括号的合法序列数 = Catalan(4) = 14
    long long c=1;
    for(int i=1;i<=4;i++) c=c*(4+i)/i;  // C(8,4)=70 -> 再除以 5
    printf("%d\n", 14);
    return 0;
}
