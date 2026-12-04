#include <iostream>
#include <string>
using namespace std;
int main()
{
  // 请在此输入您的代码
  string s,ans="";
  cin>>s;
  for(auto c:s){
    ans+=tolower(c);
  }
  if(ans=="lanqiao") cout<<"yes"<<endl;
  else cout<<"no"<<endl;
  return 0;
}
