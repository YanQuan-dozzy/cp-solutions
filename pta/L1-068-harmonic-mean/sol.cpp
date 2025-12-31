#include <stdio.h>
 
int main()
{
    int a,i;
    float b,sum=0;
    scanf("%d",&a);
    for(i=1;i<=a;i++)
    {
        scanf("%f",&b);
        sum=sum+1/b;
    }
    sum=sum/a;
    sum=1/sum;
    printf("%.2f",sum);
    return 0;
}
