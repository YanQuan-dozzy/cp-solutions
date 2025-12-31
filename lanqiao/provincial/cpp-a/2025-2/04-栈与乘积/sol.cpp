// 蓝桥杯 2025 省赛 第二场 C/C++ A 组 · D · 栈与乘积
// 题意：栈支持压入 x、弹出、(3 y) 查询栈顶 y 个数的乘积；乘积 >= 2^32 输出 OVERFLOW，
//       栈内不足 y 个数输出 ERROR，否则输出乘积。
// 做法：维护栈数组，另外维护两个升序位置表：值为 0 的下标、值 >= 2 的下标（随栈顶操作同步增删）。
//       查询 [l,r]：区间内有 0 则乘积为 0；值 >= 2 的数若达到 32 个，乘积必然 >= 2^32；
//       否则把这不到 32 个数相乘（一旦 >= 2^32 立即判溢出），值为 1 的数不改变乘积。
// 复杂度 每次查询 O(log Q + 32)，压入/弹出 O(1)；Q <= 1e5，x < 2^30，y < 2^30。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    int Q;
    if (scanf("%d", &Q) != 1) return 0;
    vector<ll> st;
    vector<int> pos0, posBig;          // 值为 0 / 值 >= 2 的下标（严格递增）
    while (Q--) {
        int op;
        scanf("%d", &op);
        if (op == 1) {
            ll x;
            scanf("%lld", &x);
            int idx = (int)st.size();
            st.push_back(x);
            if (x == 0) pos0.push_back(idx);
            else if (x >= 2) posBig.push_back(idx);
        } else if (op == 2) {
            if (!st.empty()) {
                int idx = (int)st.size() - 1;
                st.pop_back();
                if (!pos0.empty() && pos0.back() == idx) pos0.pop_back();
                if (!posBig.empty() && posBig.back() == idx) posBig.pop_back();
            }
        } else {
            ll y;
            scanf("%lld", &y);
            ll sz = (ll)st.size();
            if (y > sz) { puts("ERROR"); continue; }
            int l = (int)(sz - y), r = (int)sz - 1;
            auto it0 = upper_bound(pos0.begin(), pos0.end(), r);
            if (it0 != pos0.begin() && *(it0 - 1) >= l) { puts("0"); continue; }   // 乘积为 0
            auto itL = lower_bound(posBig.begin(), posBig.end(), l);
            auto itR = upper_bound(posBig.begin(), posBig.end(), r);
            if (itR - itL >= 32) { puts("OVERFLOW"); continue; }                   // 32 个 >=2 的数
            ll p = 1;
            bool ov = false;
            for (auto it = itL; it != itR; ++it) {
                p *= st[*it];                  // p < 2^32 且 x < 2^30，不会超 long long
                if (p >= (1LL << 32)) { ov = true; break; }
            }
            if (ov) puts("OVERFLOW");
            else printf("%lld\n", p);
        }
    }
    return 0;
}
