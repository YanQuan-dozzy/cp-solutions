// 蓝桥杯 2024 省赛 C/C++ B 组 · C · 好数
//
// 题意：从低位起第 1、3、5… 位（个位、百位…）数字为奇数，第 2、4、6… 位数字为偶数，
//       这样的数叫好数；统计 1..N（N ≤ 1e7）里好数的个数。
// 做法：枚举 + 逐位校验。个位必须是奇数，所以只枚举奇数（步长 2），再从十位往上按奇偶位判断。
//       N ≤ 1e7、最多 8 位，实测 N=1e7 约 0.05s（-O2）。
// 复杂度：O(N log N)。
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    int ans = 0;
    for (int x = 1; x <= n; x += 2) {   // 偶数的个位是偶数，不可能是好数
        int y = x / 10, pos = 2;        // 个位已通过，从十位（位号 2）开始
        bool ok = true;
        while (y) {
            int d = y % 10;
            if (pos & 1) {              // 奇数位要奇数
                if (!(d & 1)) { ok = false; break; }
            } else {                    // 偶数位要偶数
                if (d & 1) { ok = false; break; }
            }
            y /= 10;
            pos++;
        }
        if (ok) ans++;
    }
    printf("%d\n", ans);
    return 0;
}
