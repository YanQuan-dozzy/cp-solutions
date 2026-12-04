#include <iostream>
using namespace std;
int res=0;
void dfs(int x1,int x2,int num)
{
  if(num==7) {
   if(x1==0&&x2==0)
    res++;return;
}
  for(int x=0;x<=x1;x++)
  for(int y=0;y<=x2;y++)
  {
    if(x+y>=2&&x+y<=5)
    dfs(x1-x,x2-y,num+1);
  }
}
int main()
{
  dfs(9,16,0);
  cout<<res;
  return 0;
}
