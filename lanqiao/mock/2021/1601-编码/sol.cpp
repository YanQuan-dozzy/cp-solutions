#include <bits/stdc++.h>
using namespace std;
int main(){
    // 6 个字符的哈夫曼编码，权值为出现次数
    int w[6]={10,20,3,4,18,50};
    priority_queue<long long, vector<long long>, greater<long long>> pq;
    for(int i=0;i<6;i++) pq.push(w[i]);
    long long total=0;
    while(pq.size()>1){
        long long a=pq.top(); pq.pop();
        long long b=pq.top(); pq.pop();
        total += a+b;
        pq.push(a+b);
    }
    printf("%lld\n", total);
    return 0;
}
