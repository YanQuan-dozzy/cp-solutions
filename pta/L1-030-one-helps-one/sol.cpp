#include<stdio.h>
int main()
{
    struct student
    {
        int a;
        char b[9];
    }s[51];
    int n,i,j,k;
    scanf("%d",&n);
    for(i=0;i<n;i++)
    {
        scanf("%d ",&s[i].a);
        scanf("%s",&s[i].b);
    }
    for(i=0;i<n/2;i++)  
    {
        for(j=n-1;j>0;j--)
        {
            if(s[i].a!=s[j].a&&s[j].a!=2)  //判断这个学生是否为异性并判断是否已经排好座位
            {
                printf("%s %s\n",s[i].b,s[j].b);
                s[j].a=2;  //标记已经排好座位的学生
                break;
            }
        }
    }
}
