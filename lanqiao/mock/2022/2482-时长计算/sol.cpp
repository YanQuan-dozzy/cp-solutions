#include <iostream>
using namespace std;
int a1,b1,c1,a2,b2,c2,a,b,c;
char s;
int main()
{
  cin>>a1>>s>>b1>>s>>c1>>a2>>s>>b2>>s>>c2;
  if(c2-c1<0)b2-=1,c=c2+60-c1;
  else c=c2-c1;
  if(b2-b1<0)a2-=1,b=b2+60-b1;
  else b=b2-b1;
  a=a2-a1;
  printf("%02d:%02d:%02d",a,b,c);
  return 0;
}
