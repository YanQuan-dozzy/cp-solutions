#include <bits/stdc++.h>
using namespace std;
int main(){
    int n=2;
    while((long long)n*(n-1)/2 < 2020) n++;
    printf("%d\n", n);
    return 0;
}
