#include<stdio.h>
int main()
{
	int n,m,t=1;;
	scanf("%d %d",&n,&m);
	for(int i=1;i<=n+m;i++)
	{
		t=1;
		for(int j=1;j<=i;j++)
		{
			t=t*j;
		}	
	}
    printf("%d",t);
	return 0;
}
