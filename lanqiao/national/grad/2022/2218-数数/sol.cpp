#include <bits/stdc++.h>
using namespace std;
int divide(int n){
  int s=0;
  for(int i=2;i*i<=n;i++){
      while(n%i==0){
        s++;
        n/=i;
      }
    
  }
  if(n>1) return s+1;
  else return s;
}
int main()
{
  int sum=0;

  // for(int i=2333333;i<=23333333;i++){
  //    if(divide(i)==12) sum++;
  
  // }
  //cout<<sum;
  cout<<25606;
  return 0;
}
