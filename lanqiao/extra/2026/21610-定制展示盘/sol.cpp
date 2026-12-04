#include <iostream>
using namespace std;
static int isOK(long long n)
{
  for(long long i=2;i<=n/i;i++)     
    if (n%i==0) 
      return 1;
  return 0;
}
int main()
{
  int t;
  cin>>t;
  while(t--)
  {
    long long n,sum;
    cin>>n;
    if(n<=4)              
      sum=4;
    else if(isOK(n)) 
      sum=n;        
    else                      
      sum=n+1;    
    cout<<sum<<endl;
  }
  return 0;
}
