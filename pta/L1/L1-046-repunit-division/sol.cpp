#include<stdio.h>
int main(void)
{
	int cn=1; 
	int n,m=1;
	scanf("%d",&n);

	while(m<n)
    {
		m=10*m+1;
		cn++;
	}
	while(1)
	{
		printf("%d",m/n);
		if(m%n==0) break;
		m=(m%n)*10+1;
		cn++;
	}
	printf(" %d",cn);
	return 0;
}
