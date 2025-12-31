#include<stdio.h>
#include<stdlib.h>
int NUM(int age)
{
    int num[10]={0};
    int a,b,c,d;
    a=age/1000;
    b=age/100%10;
    c=age/10%10;
    d=age%10;
    num[a]++;
    num[b]++;
    num[c]++;
    num[d]++;
    if(num[a]==4||num[b]==4||num[c]==4||num[d]==4)
        return 1;
    if(num[a]==3||num[b]==3||num[c]==3||num[d]==3)
        return 2; 
    if(num[a]==1&&num[b]==1&&num[c]==1&&num[d]==1)
        return 4;
    if(num[a]==1||num[b]==1||num[c]==1||num[d]==1)
        return 3;
    else
        return 2; 
}
int main()
{
    int m,n,i;
    scanf("%d%d",&m,&n);
    for(i=0;;i++)
    {
        if(NUM(m+i)==n)
            break;
    }       
    printf("%d %04d",i,m+i);
    return 0;
}
