#include <iostream>
using namespace std;
int main()
{
 double s=1.0;
 int i=2;
 while(s<=12){
   s+=1.0/i;
  i++;
 }
 printf("%d",i-1);
  return 0;
}
