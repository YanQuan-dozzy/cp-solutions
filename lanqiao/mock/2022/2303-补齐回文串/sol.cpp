#include <iostream>
#include <algorithm>
using namespace std;
bool check(string s)
{
  for(int i=0,j=s.size()-1;i<s.size()/2;i++,j--)
  {
    if(s[i]!=s[j]) return false; 
  }
  return true;
}
int main()
{
  string s;
  cin>>s;
  for(int i=0;i<s.size();i++)
  {
    string cs=s;
    string tmp=s.substr(0,i);
    reverse(tmp.begin(),tmp.end());
    cs+=tmp;
    if(check(cs)){
      cout<<cs<<endl;
      break;
    }
  }
  return 0;
}
