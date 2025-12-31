# include<stdio.h>
int main()
{
	int a,b,gender,height,weight;
	scanf("%d",&a);
	for(b=0;b<a;b++)
	{
		scanf("%d %d %d",&gender,&height,&weight);
		if(gender==1)
		{
			if(height>130)
			{
				printf("ni li hai! ");
			}
			if(height==130)
			{
				printf("wan mei! ");
			}
			if(height<130)
			{
				printf("duo chi yu! ");
			}
			if(weight>27)
			{
				printf("shao chi rou!\n");
			}
			if(weight==27)
			{
				printf("wan mei!\n");
			}
			if(weight<27)
			{
				printf("duo chi rou!\n");
			}
		}
		if(gender==0)
		{
			if(height>129)
			{
				printf("ni li hai! ");
			}
			if(height==129)
			{
				printf("wan mei! ");
			}
			if(height<129)
			{
				printf("duo chi yu! ");
			}
			if(weight>25)
			{
				printf("shao chi rou!\n");
			}
			if(weight==25)
			{
				printf("wan mei!\n");
			}
			if(weight<25)
			{
				printf("duo chi rou!\n");
			}
		}
	}
	return 0;
}
