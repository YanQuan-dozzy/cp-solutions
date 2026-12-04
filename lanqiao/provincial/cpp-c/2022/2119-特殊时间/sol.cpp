#include <bits/stdc++.h>
using namespace std;
// 判断 4 位串是否由 3 个一种数字 + 1 个另一种数字组成，返回这两类数字（-1 表示不合法）
bool pat(int v,int &a,int &b){
    int c[10]={0};
    for(int i=0;i<4;i++){ c[v%10]++; v/=10; }
    int one=-1, three=-1, kinds=0;
    for(int d=0;d<10;d++){
        if(!c[d]) continue;
        kinds++;
        if(c[d]==1) one=d;
        else if(c[d]==3) three=d;
    }
    if(kinds!=2 || one<0 || three<0) return false;
    a=three; b=one;
    return true;
}
int main(){
    // 三个 4 位段必须用同一对数字（"3 个一种 + 1 个另一种"），年份只有 4 种排法
    long long ans=0;
    int md[13]={0,31,28,31,30,31,30,31,31,30,31,30,31};
    for(int t=0;t<10;t++)for(int s=0;s<10;s++){
        if(t==s) continue;
        int cy=0, cd=0, ct=0;
        for(int y=1;y<=9999;y++){ int a,b; if(pat(y,a,b)&&a==t&&b==s) cy++; }
        if(!cy) continue;
        for(int m=1;m<=12;m++)for(int d=1;d<=md[m];d++){ int a,b; if(pat(m*100+d,a,b)&&a==t&&b==s) cd++; }
        for(int h=0;h<24;h++)for(int mi=0;mi<60;mi++){ int a,b; if(pat(h*100+mi,a,b)&&a==t&&b==s) ct++; }
        ans += (long long)cy*cd*ct;
    }
    printf("%lld\n", ans);
    return 0;
}
