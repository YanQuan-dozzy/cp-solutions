#include <iostream>
using namespace std;
#include <string>
int main()
{
  // 请在此输入您的代码
  int sum=0;
  string s[60];
  for(int i=0;i<30;i++){
    cin>>s[i];
  }
  for(int i=1;i<29;i++){
    for(int j=1;j<59;j++){
      if(int(s[i][j])<int(s[i][j-1])){
        if(int(s[i][j])<int(s[i][j+1]) && int(s[i][j])<int(s[i-1][j]) && int(s[i][j])<int(s[i+1][j])){
          sum++;
        }
      }
    }
  }
  cout<<sum;
  return 0;
}
