#include<stdio.h>
int main()
{
    int a,b,c,d;
    scanf("%d %d %d %d",&a,&b,&c,&d);
    if(c>=a&&d>=a)   
    {
        printf("%d-Y %d-Y\n",c,d);
        printf("huan ying ru guan");
    }
    else if(c>=a&&d<a)  //第一个人大于等于禁入年龄线 第二人小于 
    {
        if(c>=b)   //第一个人大于等于陪同年龄线 
        {
            printf("%d-Y %d-Y\n",c,d);
            printf("qing 1 zhao gu hao 2");
        } 
        else    //第一个人小于陪同年龄线 
        {
        printf("%d-Y %d-N\n",c,d);
        printf("1: huan ying ru guan");
        } 
    }
    else if(d>=a&&c<a) //第二个人大于等于禁入年龄线 第一人小于 
    {
        if(d>=b)   //第二个人大于等于陪同年龄线 
        {
        printf("%d-Y %d-Y\n",c,d);
        printf("qing 2 zhao gu hao 1");
        } 
        else    //第二个人小于陪同年龄线 
        {
            printf("%d-N %d-Y\n",c,d);
            printf("2: huan ying ru guan");
    } 
    }
    else         //两个人都小于禁入年龄线 
    {
        printf("%d-N %d-N\n",c,d);
        printf("zhang da zai lai ba");
    } 
    return 0;
} 
