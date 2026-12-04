#include <iostream>
using namespace std;
int main()
{
  string s;cin>>s;
  int x=0,y=0;
  for(char c:s){
    if(c=='U')x--;
    if(c=='D')x++;
    if(c=='L')y--;
    if(c=='R')y++;
  }
  cout<<x<<" "<<y;
  // 请在此输入您的代码
  return 0;
}
