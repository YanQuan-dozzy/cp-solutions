#include <stdio.h>
int main()
{
    int n;
    scanf("%d",&n);
    int v=1;
    int i;
    for(i=1;i<=n;i++)
    {
    	v=v*2;
    }
    printf("2^%d = %d",n,v);
}

