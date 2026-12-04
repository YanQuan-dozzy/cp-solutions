#include <bits/stdc++.h>
using namespace std;
vector<set<char>>st;
void solve(string&s){
  vector<bool>val(4);
  set<char>special;
  for(auto&c:s){
    int f=0;
    for(int i=0;i<4;i++){
      if(st[i].find(c)!=st[i].end()){
        if(i==3) special.insert(c);
        f=1;
        val[i]=true;
        break;
      }
    }
    if(f==0){
      cout<<0<<endl;
      return;
    }
  }
  int cnt=0,n=s.size();
  for(int i=0;i<4;i++) cnt+=val[i];
  if(n>=12&&(cnt==4||(cnt==3&&special.size()>=3))) cout<<3<<endl;
  else if(n>=8&&cnt>=2) cout<<2<<endl;
  else if(n>=6) cout<<1<<endl;
  else cout<<0<<endl;
  return;
}
int main()
{
  int T;
  cin>>T;
  getchar();
  st=vector<set<char>>(4);
  for(char i='A';i<='Z';i++) st[0].insert(i);
  for(char i='a';i<='z';i++) st[1].insert(i);
  for(char i='0';i<='9';i++) st[2].insert(i);
  string s="~!@#$%^&*()_";
  for(char c:s) st[3].insert(c);
  while(T--){
    string a;
    getline(cin,a);
    solve(a);
  }
  return 0;
}
