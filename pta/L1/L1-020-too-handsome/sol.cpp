#include <stdio.h>
int a[1000000];  // 4 MB：放全局，避免 Windows 1 MB 栈溢出
int main()
{
    int l,m,n,o,b,t=0;
    scanf("%d",&m);
    for(int i=1;i<=m;i++)
    {
        scanf("%d",&n);
        for(int j=1;j<=n;j++)
        {
            scanf("%d",&o);
            if(n!=1)
                a[o]=1;
        }
    }
    scanf("%d",&b);
    for(int i=1;i<=b;i++)
    {
        scanf("%d",&l);
        if(a[l]==0)
        {
            if(t!=0) printf(" ");
            printf("%05d",l);
            a[l]=1;
            t++;
        }
    }
    if(t==0) printf("No one is handsome");
    return 0;
}
