#include <bits/stdc++.h>
using namespace std;
int main(){
    int n,b,c;
    cin>>n;
    int e[n]={0};
    double a[n],sum=0;
    for(int i=0;i<n;i++)
        cin>>a[i];
    do{
        cin>>b>>c;
        if(!b)
            break;
        sum+=a[b-1]*c;//计算总营业额
        e[b-1]+=c;//计算每种面卖出的碗数
    }while(b);
    for(int i=0;i<n;i++){
        printf("%d\n",e[i]);
    }
    printf("%.2lf",sum);
    return 0;
}
