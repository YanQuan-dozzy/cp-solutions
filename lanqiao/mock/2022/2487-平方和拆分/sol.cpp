#include<bits/stdc++.h>
using namespace std;
int main(){
  int ans = 0;
  for(int i = 1;i<=2021;i++){
    bool flag = false;
    for(int a = 0;a*a<=i;a++){
      for(int b = 0;b*b<=i;b++){
        if(a*a + b*b == i){
          flag = true;
          break;
        }
      }
    }
    if(flag){
      ans++;
    }
  }
  cout<<ans<<endl;
  return 0;
}
