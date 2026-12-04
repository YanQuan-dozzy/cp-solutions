#include <iostream>
#include <cmath>
#include <unordered_set>
typedef unsigned long long int ll;
using namespace std;
unordered_set<ll> s;
ll L,R,sum,num,good;
int main()
{
  cin>>L>>R;
  for(int i=0;i<=5;i++)//2022的起始位置
  {
    for(int j=0;j<=pow(10,i)-1;j++)//小位
    {
      for(int n=0;n<=pow(10,5-i)-1;n++)//大位
      {
        num=2022*pow(10,i)+j+n*pow(10,i+4);
        if(s.find(num)==s.end()) s.insert(num);//如果没有重复就插入
      }
    }
  }
  for(auto iter=s.begin();iter!=s.end();iter++)
  {
    if((*iter)>=L && (*iter)<=R) sum+=(*iter);//找满足要求的“好数”
  }
  cout<<sum<<endl;
  return 0;
}
