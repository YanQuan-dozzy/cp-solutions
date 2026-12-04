#include <iostream>
using namespace std;
int main()
{
  // 请在此输入您的代码
  string s;
  cin >>s;
  for(int i=0;i<s.length()-1;i++){
    if(s[i]>=s[i+1]){cout << "NO";return 0;}
  }
  cout << "YES";
  return 0;
}
