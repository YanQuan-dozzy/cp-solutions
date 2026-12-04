#include <iostream>
using namespace std;
int main()
{
  int n,m=10,i,x;
  scanf("%d",&n);
  for(i=1;i<10;i++)
  if(n%m==0)
  {x++;m=m*10;}
  printf("%d",x);
  return 0;
}
