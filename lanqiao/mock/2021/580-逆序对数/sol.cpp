#include <bits/stdc++.h>
using namespace std;
int a[]={87,39,35,1,99,10,54,1,46,24,74,62,49,13,2,80,24,58,8,14,83,23,97,85,3,2,86,10,71,15};
int main(){
    int n=sizeof(a)/sizeof(int), cnt=0;
    for(int i=0;i<n;i++)for(int j=i+1;j<n;j++) if(a[i]>a[j]) cnt++;
    printf("%d\n", cnt);
    return 0;
}
