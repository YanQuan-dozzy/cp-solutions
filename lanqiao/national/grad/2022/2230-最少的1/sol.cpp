#include<iostream>
#include<deque>
#include<cstring>
//1e6 2^20
using namespace std;
const int N=1e6+5;
int d[N];
int main(void)
{
    int k;cin>>k;
    memset(d,20,sizeof d);
    deque<int> dq;
    dq.push_back(1);
    d[1%k]=1;
    while(dq.size()){
        int tp=dq.front();
        dq.pop_front();
        if(d[tp*2%k]>d[tp]){
            dq.push_front(tp*2%k);
            d[tp*2%k]=d[tp];
        }
        if(d[(tp+1)%k]>d[tp]+1){
            dq.push_back((tp+1)%k);
            d[(tp+1)%k]=d[tp]+1;
        }
    }
    cout<<d[k%k]<<endl;
    return 0;
}
