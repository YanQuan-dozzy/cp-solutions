#include <bits/stdc++.h>
using namespace std;
int main(){
    int a,b,t; scanf("%d %d %d",&a,&b,&t);
    int tot=a*60+b+t;
    printf("%d\n%d\n", tot/60, tot%60);
    return 0;
}
