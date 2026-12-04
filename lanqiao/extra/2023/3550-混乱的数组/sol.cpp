#include <iostream>
using namespace std;

int main()
{
  int x,sum1=0,sum2=0,a=0,b=1,i,h,g,m;
  cin>>x;
  if(x==1)         //1比较特殊直接排除掉
  cout<<b+1<<endl;
  else
  {
  for(i=0;i<x;i++)  //判断数组长度
  {
    sum1=sum1+a;
    a++;
    sum2=sum2+b;
    b++;
    if(x>=sum1&&x<=sum2)
    {
    printf("%d\n",b);
    break;
    };
  };
  };
  int s[b];
  if(x==1)     //跟上面一样把1排除掉
  {
    printf("2 1");
  }
  else
  {
  for(i=b-1;i>=0;i--)   //数组初始化为递减的等差数列初始值为b
  {
    s[i]=b-i;
  };
  s[0]=x-sum1+1;       //确定第一个数字
  if(x-sum1<sum2-x)    //确定操作次数
  g=x-sum1;
  if(x-sum1>=sum2-x)
  g=sum2-x;
  for(m=0;m<g;m++)
  {
  for(i=1;i<b-2*m-1;i++)  //除第一个数与最后一个数每个数减一，每重复一次需要减一的数减少两个从后向前
  {
   s[i]--;
  };
  };
  for(i=0;i<b;i++)
  cout<<s[i]<<" ";
  };
  return 0;
}
