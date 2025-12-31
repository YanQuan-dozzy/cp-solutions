#include <bits/stdc++.h>
using namespace std;
inline int max(int a,int b){return a>b?a:b;}
int main()
{
    int n;cin>>n;
    stack<int> a,b;
    int cnt = 0;
    int maxh = 0;
    while(n--){
        int c;cin>>c;
        if(a.empty()||c<a.top()) a.push(c);
        else{
            if(b.empty()||c>b.top()) b.push(c);
            else{
                maxh = max(maxh,a.size());
                while(a.size()) a.pop();
                cnt++;
                while(!b.empty()&&b.top()>c){
                    a.push(b.top());
                    b.pop();
                }
                a.push(c);
            }
        }
    }
    if(!a.empty()){
        maxh = max(maxh,a.size());
        cnt++;
        while(!a.empty())
            a.pop();
    }
    if(!b.empty()){
        maxh = max(maxh,b.size());
        cnt++;
        while(!b.empty())
            b.pop();
    }
    cout<<cnt<<" "<<maxh;
    return 0;
}
