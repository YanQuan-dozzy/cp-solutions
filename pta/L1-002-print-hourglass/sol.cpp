#include<stdio.h>
#include<math.h>
int main()
{
	int i = 0, j = 0, k = 0;
	int num = 0,hangshu=0,shengyu=0;
	char ch = 0;
	scanf("%d %c", &num, &ch);
	int temp = (num + 1) / 2;
	hangshu = (int)sqrt(temp);
	for (i = 0;i < hangshu;i++)
	{
		for (j = 0;j < i;j++)
		{
			printf(" ");
		}
		for (k = 0;k < 2 * (hangshu - i) - 1;k++)
		{
			printf("%c", ch);
		}
		printf("\n");
	}
	for (i = 1;i < hangshu;i++)
	{
		for (j = hangshu - i - 1;j > 0;j--)
		{
			printf(" ");
		}
		for (k = 0;k < 2 * (i + 1) - 1;k++)
		{
			printf("%c", ch);
		}
		printf("\n");
	}
	shengyu = num - (2 * hangshu * hangshu - 1);
	printf("%d", shengyu);
	return 0;
}
