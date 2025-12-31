#include<stdio.h>
int main()
{
  int a,b;
  float x;
  scanf("%d%d",&a,&b);
  x=1.0*a/b;
  if(b<0)
      printf("%d/(%d)=%.2f",a,b,x);
  else if(b==0)
      printf("%d/%d=Error",a,b);
  else
      printf("%d/%d=%.2f",a,b,x);
    return 0;
}
