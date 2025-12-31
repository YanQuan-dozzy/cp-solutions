#include<stdio.h>
int main(){
	int n,m,k;
	char x[10];
	scanf("%d %s %d %d",&n,&x,&m,&k);
	if(n==k){
		printf("mei you mai %s de\n",x);
	}else if(m==k){
		printf("kan dao le mai %s de\n",x);
	}else{
		printf("wang le zhao mai %s de\n",x);
	}
	return 0;
}
