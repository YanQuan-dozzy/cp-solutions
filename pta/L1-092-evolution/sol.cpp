#include <stdio.h>
int main()
{
	int T;
    scanf("%d",&T);
	while(T--)
	{
		int a,b,c;
        scanf("%d %d %d",&a,&b,&c);
		if(a*b==c) 
            printf("Lv Yan\n");
		else if(a+b==c) 
            printf("Tu Dou\n");
		else 
            printf("zhe du shi sha ya!\n");
	}
	return 0;
}
