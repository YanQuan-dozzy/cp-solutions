#include <iostream>
#include <set>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n, m;
    int q;
    cin >> n >> m >> q;

    set<int> rows;     // 被释放技能的行
    set<int> cols;     // 被释放技能的列

    while (q--) {
        int t, c;
        cin >> t >> c;

        if (t == 0) {
            rows.insert(c);
        } else {
            cols.insert(c);
        }
    }

    long long r = rows.size();
    long long c = cols.size();

    // 容斥原理：危险格子数 = 行覆盖 + 列覆盖 - 行列交叉覆盖
    long long dangerous = r * m + c * n - r * c;
    long long safe = n * m - dangerous;

    cout << safe << '\n';
    return 0;
}
