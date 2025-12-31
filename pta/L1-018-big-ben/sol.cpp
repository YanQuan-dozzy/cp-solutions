#include<stdio.h>
int main()
{
    int h,m;
    scanf("%d:%d",&h,&m);
    if(h>12 && h<24)   
    {
        h %= 12;  
        int n = m==0 ? h:(h+1);
        for (int i = 0; i < n; i++)
        {
            printf("Dang");
        }
    }
    else 
    {
        printf("Only %02d:%02d.  Too early to Dang.",h,m);
    }
    return 0;
}
