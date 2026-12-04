#include<stdio.h>
int main()
{
    long long year,day;
    for(year=1900,day=0;year<=9999;year++)
    {    
        if ((year%4==0&&year%100!=0)||year%400==0)
        {
            if(year%10==2||year/10%10==2||year/100%10==2|year/1000==2)
                day+=366;
            else
                day+=180;
        }
        else
        {
            if(year%10==2||year/10%10==2||year/100%10==2|year/1000==2)
                day+=365;
            else
                day+=179;
        }
    }
    printf("%lld",day);
    return 0;
}
