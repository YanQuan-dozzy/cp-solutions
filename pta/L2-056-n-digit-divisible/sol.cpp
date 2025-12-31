#include <bits/stdc++.h>
using namespace std;

int n;
long long A, B;
vector<long long> ans;

void dfs(long long pref, int len) {
    if (len == n) {
        if (pref >= A && pref <= B) ans.push_back(pref);
        return;
    }
    int nl = len + 1;
    int start = (len == 0) ? 1 : 0;          // 首位不能为 0
    for (int d = start; d <= 9; ++d) {
        long long np = pref * 10 + d;
        if (np % nl == 0) dfs(np, nl);        // 前 nl 位能被 nl 整除
    }
}

int main() {
    scanf("%d %lld %lld", &n, &A, &B);
    dfs(0, 0);

    if (ans.empty()) { puts("No Solution"); return 0; }
    for (long long x : ans) printf("%lld\n", x);   // 已是递增序
    return 0;
}
