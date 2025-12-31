#include<stdio.h>
int main()
{
    int R,h,w;
    scanf("%d",&R);
    int   weight;
    for(int i=0;i<R;i++){
        scanf("%d %d",&h,&w);
    weight=(h-100)*0.9*2;
    if(w-weight<weight*0.1&&w-weight>(-weight*0.1))
        printf("You are wan mei!\n");
    else if(w-weight>=weight*0.1)
        printf("You are tai pang le!\n");
    else
        printf("You are tai shou le!\n");
    }
    return 0;
}
