#include <bits/stdc++.h>
using namespace std;
int main(){
    int n; scanf("%d",&n);
    set<int> s;
    for(int i=0;i<n;i++){
        char t[20]; long long id;
        scanf("%s %lld", t, &id);
        s.insert((int)id);
    }
    for(int v: s) printf("%d\n", v);
    return 0;
}
