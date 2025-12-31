#include<stdio.h>
int main()
{
    int a[1001]={0};
    int n,m,x,mnum=0,num,k=0; 
    scanf("%d",&n);
    while(n--)
    {
        scanf(" %d",&m);
        for(int i=0;i<m;i++)
        {
            scanf(" %d",&x);
            x>k?k=x:k;
            a[x]++;
        }
    }
    for(int i=0;i<=k;i++)
    {
        if(a[i]>=mnum)
        {
            mnum=a[i];
            num=i;
        }
    } 
    printf("%d %d",num,mnum);
    return 0;
}
 
