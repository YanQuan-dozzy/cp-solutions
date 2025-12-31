#include<stdio.h>
int main(){
	int sum=0,i,j,n,cnt[10001];//cnt用于记录数字 
	char ch[10001][9];//ch用于记录名字 
	scanf("%d",&n);
	getchar();
	for(i=0;i<n;i++){
		scanf("%s %d",&ch[i],&cnt[i]);
		sum+=cnt[i];
	}
	sum=sum/n/2;//求出平均数的一半 
	printf("%d ",sum);//先输出sum 
	int min,flag=0;//min记录最小差值，falg记录名字的下标 
	min=cnt[0]-sum;
	if(min<0){
		min*=-1;//取绝对值 
	}
	for(i=0;i<n;i++){
		j=cnt[i]-sum;
		if(j<0){
			j*=-1;//取绝对值 
		}
		if(j<min){
			flag=i;
			min=j;
		}
	}
	printf("%s",ch[flag]);
}
