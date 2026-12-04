// 蓝桥 21236 刻痕（2025 国赛 Python B 组 I 同名题，按题解区 AC 实现转写）
// 统计所有「单点 / 水平连续段 / 竖直连续段」刻痕矩形两两相交的非法有序对数：
// ans = total^2 - bad，bad 分单点-单点、单点-段、段-段（水平/竖直/交叉）逐项累加。
// 逐行扫描，维护每列的竖直连续长度 v_len 与三组辅助量 (A,B,D) 求「水平×竖直」交叉项。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 i128;
static string fmt(i128 v) {
    if (v == 0) return "0";
    bool neg = v < 0; if (neg) v = -v;
    string s;
    while (v) { s.push_back('0' + (int)(v % 10)); v /= 10; }
    if (neg) s.push_back('-');
    reverse(s.begin(), s.end());
    return s;
}

int main() {
    int n, m;
    if (!(cin >> n >> m)) return 0;
    int mx = max(n, m);
    vector<i128> C2(mx + 1), C4(mx + 1), SUM(mx + 1);
    for (int x = 0; x <= mx; ++x) {
        C2[x] = (i128)x * (x - 1) / 2;
        if (x >= 4) C4[x] = (i128)x * (x - 1) * (x - 2) * (x - 3) / 24;
        SUM[x] = (i128)x * (x + 1) * (x + 2) / 6 - x;
    }

    i128 single = 0, h_total = 0, v_total = 0;
    i128 bad_hh = 0, bad_vv = 0, sum_h = 0, sum_v = 0, cross_hv = 0;

    vector<ll> v_len(m, 0), A(m, 0), B(m, 0), D(m, 0);

    string row;
    for (int _ = 0; _ < n; ++_) {
        cin >> row;
        int pos = 0;
        while (pos < m) {
            int l = -1;
            for (int i = pos; i < m; ++i) if (row[i] == '1') { l = i; break; }
            if (l < 0) {  // 余下全 0，收尾这些列的竖直段
                for (int col = pos; col < m; ++col) {
                    ll L = v_len[col];
                    if (L) {
                        i128 num = C2[L];
                        v_total += num;
                        bad_vv += num * num - 2 * C4[L];
                        sum_v += SUM[L];
                        cross_hv += (i128)L * B[col] - D[col] - A[col];
                        v_len[col] = 0; A[col] = B[col] = D[col] = 0;
                    }
                }
                break;
            }
            for (int col = pos; col < l; ++col) {  // 0 处结束竖直段
                ll L = v_len[col];
                if (L) {
                    i128 num = C2[L];
                    v_total += num;
                    bad_vv += num * num - 2 * C4[L];
                    sum_v += SUM[L];
                    cross_hv += (i128)L * B[col] - D[col] - A[col];
                    v_len[col] = 0; A[col] = B[col] = D[col] = 0;
                }
            }
            int r = m;
            for (int i = l; i < m; ++i) if (row[i] == '0') { r = i; break; }
            ll L = r - l;
            single += L;
            i128 num = C2[L];
            h_total += num;
            bad_hh += num * num - 2 * C4[L];
            sum_h += SUM[L];
            ll h = L - 1, delta = L - 2;
            for (int col = l; col < r; ++col) {
                ll old = v_len[col], old1 = old + 1;
                v_len[col] = old1;
                A[col] += h;
                B[col] += h * old1;
                D[col] += h * old * old1;
                h += delta;
                delta -= 2;
            }
            pos = r;
        }
    }
    for (int col = 0; col < m; ++col) {
        ll L = v_len[col];
        if (L) {
            i128 num = C2[L];
            v_total += num;
            bad_vv += num * num - 2 * C4[L];
            sum_v += SUM[L];
            cross_hv += (i128)L * B[col] - D[col] - A[col];
        }
    }

    i128 total = single + h_total + v_total;
    i128 bad = single + 2 * sum_h + 2 * sum_v + bad_hh + bad_vv + 2 * cross_hv;
    cout << fmt(total * total - bad) << "\n";
    return 0;
}
