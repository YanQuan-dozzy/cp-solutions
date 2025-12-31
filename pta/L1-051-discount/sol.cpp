#include <stdio.h>
int main()
{
    int price,discount;
    double sum;
    scanf("%d %d",&price,&discount);
    sum = price*discount*0.1;
    printf("%.2lf",sum);
}

