#include <bits/stdc++.h>
using namespace std;

int n,c,b;
int main()
{
  ios::sync_with_stdio(false),cin.tie(nullptr);
  cin>>n>>c>>b;
  vector<int> s(n),a(n);

  for(int i=0;i<n;++i) cin>>s[i];
  for(int i=0;i<n;++i) cin>>a[i];

  multiset<int> st;
  int sum = 0;
  int res = 0;
  for(int i=0;i<n;++i){
    b = min(c,b+s[i]);
    if(s[i]>0){
      st.insert(s[i]);
      sum += s[i];
    }
    while(sum+b > c){
      int mi = *st.begin();
      st.erase(st.begin());
      sum -= mi;
      int t = sum+b;
      if(t < c) {
        st.insert(c-t);
        sum = c-b;
      }
    }

    if(sum+b < a[i])
    {
      cout<<-1<<endl;
      return 0;
    }

    while(b<a[i])
    {
      int t = *st.rbegin();
      st.erase(prev(st.end()));
      b += t;
      sum -= t;
      res++;
    }
  }
  cout<<res<<endl;
  return 0;
}
