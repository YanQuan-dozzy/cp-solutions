#include<stdio.h>
int main()
{
    float t,s,a;
    scanf("%f%f",&t,&s);
    a=t/(s*s);
    printf("%.1f\n",a);
    if(a>25)
        printf("PANG");
    else
        printf("Hai Xing");
    return 0;
}
