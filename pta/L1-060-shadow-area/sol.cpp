#include<stdio.h>
int main()
{
    int x,y,S;
    scanf("%d%d",&x,&y);
    S=(100*100-100*y-100*(100-x))/2;
    printf("%d",S);
    return 0;
}
