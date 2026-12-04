#include <bits/stdc++.h>
using namespace std;
const double eps=1e-8;
int main() {
    int n;
    cin>>n;
    long long int ans=0;
    double last=-1;
    
    for (int i=0;i<n;i++) {
        long long int x;
        cin>>x;
        double cur=log2(x);
        if (cur<last-eps) {
            int k=ceil(last-cur-eps);
            ans+=k;
            cur+=k;
        }
        last=cur;
    }
    cout<<ans<<endl;
    return 0;
}
