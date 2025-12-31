#include<stdio.h>
#include<string.h>
int main(){
    char a[101][101],ch;
    int i,j,n,h,l;
    scanf("%d",&n);
    getchar();
    h=0;l=0;
    while((ch=getchar())!='\n'){
        h+=l/n;
        l%=n;
        a[h][l++]=ch;
    }
    for(i=0;i<n;i++){ 
        for(j=h;j>=0;j--){
            putchar(a[j][i]?a[j][i]:' ');
        }
        putchar('\n');
    }

}
