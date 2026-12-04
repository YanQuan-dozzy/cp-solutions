#include <bits/stdc++.h>
using namespace std;
int main(){
    // 要能表示到 10000，需要 2^k-1 >= 10000，k=14
    int k=0;
    while((1<<k)-1 < 10000) k++;
    printf("%d\n", k);
    return 0;
}
