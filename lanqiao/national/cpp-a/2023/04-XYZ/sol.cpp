// 蓝桥杯 2023 国赛 C/C++ A 组 · D · XYZ
// 对每组询问 [L,R]，统计满足 X+Y=Z 且 L≤X,Y,Z≤R 的有序三元组个数。
// 固定 Z=z，X,Y∈[L,R] 且 X+Y=z 的方案数：z∈[2L,R] 时为 z-2L+1（上升段），
// 其余为 0。令 k=R-2L+1，则答案为 1+2+...+k = k(k+1)/2；k≤0 时为 0。
// 每组询问 O(1)，T≤1e5，64 位整数。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        long long L, R;
        cin >> L >> R;
        long long k = R - 2 * L + 1;
        if (k <= 0) {
            cout << 0 << "\n";
        } else {
            cout << k * (k + 1) / 2 << "\n";
        }
    }
    return 0;
}
