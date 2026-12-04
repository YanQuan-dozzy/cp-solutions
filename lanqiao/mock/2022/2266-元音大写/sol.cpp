#include <bits/stdc++.h>
using namespace std;
int main()
{
  string m,n="aeiou";
  cin>>m;
  for(int i=0;i<m.size();i++)
  if(n.find(m[i])!=string::npos)
  m[i]=toupper(m[i]);
  cout<<m;
  return 0;
}
