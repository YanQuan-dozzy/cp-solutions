#include<stdio.h>
int main(){
    int n,a,b;
    char name[5];
    scanf("%d",&n);
    for(int i=0;i<n;i++){
        scanf("%s %d %d",name,&a,&b);
        if(!(a<=20&&a>=15)||!(b<=70&&b>=50)){
            printf("%s\n",name);
        }
    }
    return 0;
}
