// 蓝桥杯 2022 国赛 C/C++ B 组 · D · 最大数字
// 题意：对 N 的每一位可循环 +1 / -1，总共 +1 不超过 A 次、-1 不超过 B 次，求能得到的最大数。
// 做法：从高位到低位贪心。每一位枚举目标数字 t=9..0，
//       到 t 的加 1 步数 up=(t-d+10)%10，减 1 步数 dn=(d-t+10)%10；
//       只要 up≤A 或 dn≤B 即可到达，取可行的最大 t，扣掉较便宜方向的步数。
// 正确性：各位操作相互独立，后缀保持原样代价为 0，故高位优先取最大不会损害后缀。
// 复杂度：O(L·10)，L≤18；A,B≤100。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    int A, B;
    cin >> s >> A >> B;

    string ans;
    for (char c : s) {
        int d = c - '0';
        int best = d;
        for (int t = 9; t >= 0; t--) {
            int up = (t - d + 10) % 10;
            int dn = (d - t + 10) % 10;
            if (up <= A || dn <= B) {
                best = t;
                if (up <= A && (dn > B || up <= dn)) A -= up;
                else B -= dn;
                break;
            }
        }
        ans.push_back(char('0' + best));
    }
    cout << ans << "\n";
    return 0;
}
