#include <iostream>
using namespace std;
int main()
{
  struct Time{
    int UI = 0;
    int time = 0;
  };
  int n;
  cin>>n;
  Time arr[n];
  for(int i=0;i<n;i++){
    int h,m,s,U,I;
    scanf("%d:%d:%d",&h,&m,&s);
    cin>>U>>I;
    arr[i].time=h*3600+m*60+s;
    arr[i].UI=U*I;
  }
  int sum = 0;
  for(int i=1;i<n;i++){
    sum = sum +(arr[i].time-arr[i-1].time)*arr[i-1].UI;
  }
  cout<<sum;

  return 0;
}
