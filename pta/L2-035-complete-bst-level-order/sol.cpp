#include<bits/stdc++.h>
using namespace std;
const int N=1e5+10;
int n,m,ans=1;
int a[N],b[N],top=1;
void dfs(int x){
	if(x<=n){
		dfs(x*2);
		dfs(x*2+1);	
		b[x]=a[top++];
	}	
}
int main()
{
	int i,j;
	scanf("%d",&n);
	for(i=1;i<=n;i++){
		scanf("%d",&a[i]);
	}
	dfs(1);
	for(i=1;i<=n;i++){
		if(i!=1) printf(" ");
		printf("%d",b[i]);
	}
	return 0;
	
}
