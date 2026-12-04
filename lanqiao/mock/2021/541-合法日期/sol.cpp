#include <bits/stdc++.h>
using namespace std;
int main(){
    int md[13]={0,31,28,31,30,31,30,31,31,30,31,30,31};
    int m,d; scanf("%d %d",&m,&d);
    bool ok = (m>=1&&m<=12&&d>=1&&d<=md[m]);
    printf("%s\n", ok?"yes":"no");
    return 0;
}
