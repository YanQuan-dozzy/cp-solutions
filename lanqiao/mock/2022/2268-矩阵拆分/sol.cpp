#include <iostream>
#include <cmath>
using namespace std;
int main()
{
  // 请在此输入您的代码
 int x,y,n,m;
 int min,sum,num;
 min=100*100;
 for(n=1;n<=100;n++)
 {
   for(m=1;m<=100;m++)
   {
     for(x=1;x<=100;x++)
     {
       for(y=1;y<=100;y++)
       {
         sum=((x*x+2*x*y-x)*y)/2+(n+2*m-3)*x*y;
         if(sum==2022)
         {
           num=x*y;
           if(num<min)
           {
             min=num;
           }
         }
       }
     }
   }
 }
 cout<<min;
  return 0;
}
