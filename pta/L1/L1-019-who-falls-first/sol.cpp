#include<stdio.h>
 
int main(){
    int A,B;
    scanf("%d %d",&A,&B);
    int l;
    scanf("%d",&l);
    int a_1,a_2,b_1,b_2,x=0,y=0;
    for(int i=0;i<l;i++){
        scanf("%d %d %d %d",&a_1,&a_2,&b_1,&b_2);
        if(a_2==a_1+b_1&&b_2!=a_1+b_1){
			x++;
            if(x==A+1){
                printf("A\n");
		        printf("%d",y);
                break;
            }
        }
		if(b_2==a_1+b_1&&a_2!=a_1+b_1){
			y++;
            if(y==B+1){
                printf("B\n");
		        printf("%d",x);
                break;
            }
        }
    }
}
