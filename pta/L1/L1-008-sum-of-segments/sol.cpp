#include<stdio.h>
int main()
{
	int A, B;
	scanf("%d %d", &A, &B);
	int count = 0, sum = 0;
	for (int i = A; i <= B; i++)
	{
		count++;
		printf("%5d", i);
		sum += i;
		if (count % 5 == 0 && i != B)
			printf("\n");
	}
	printf("\nSum = %d", sum);
	return 0;
}
