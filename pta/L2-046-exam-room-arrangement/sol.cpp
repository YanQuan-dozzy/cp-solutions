#include <bits/stdc++.h>
using namespace std;
 
int n, c;
int res;
 
int main() {
    cin >> n >> c;
 
    priority_queue<int> q; // 大根堆
    for (int i = 0; i < n; i ++) {
        string name;
        int x;
        cin >> name >> x;
        cout << name << ' ' << (x + c - 1) / c << endl;
        res += x / c;
        if (x % c) q.push(x % c);
    }
 
    vector<int> sc;
    while (!q.empty()) {
        int t = q.top(); q.pop();
        bool ok = false;
        for (int i = 0; i < sc.size(); i ++) 
            if (t <= c - sc[i]) {
                ok = true;
                sc[i] += t;
                break;
            }
        if (!ok) {
            sc.push_back(t);
            res ++;
        }
    }
 
    cout << res;
    return 0;
}
