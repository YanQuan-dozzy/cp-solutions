// 2193 最大数字：逐位 DFS，+1 消耗 A、-1 消耗 B（可跨 0/9 循环）
// 来源：题解区 Python AC（301B）等价改写
#include <bits/stdc++.h>
using namespace std;

string s;
int A, B;
unsigned long long bestAns = 0;

void dfs(int i, unsigned long long v, int a, int b) {
    if (i == (int)s.size()) {
        bestAns = max(bestAns, v);
        return;
    }
    int x = s[i] - '0';
    // 方案一：用 A 尽量把这一位加到 9（不跨越回绕，回绕到 0 只会更小）
    int d = min(a, 9 - x);
    dfs(i + 1, v * 10 + (x + d), a - d, b);
    // 方案二：用 B 把这一位向下回绕到 9，需要 x+1 次
    if (b >= x + 1) dfs(i + 1, v * 10 + 9, a, b - x - 1);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> s >> A >> B;
    dfs(0, 0, A, B);
    cout << bestAns << '\n';
    return 0;
}
