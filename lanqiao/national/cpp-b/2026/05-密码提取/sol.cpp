// 蓝桥杯 2026 国赛 C/C++ B 组 · E · 密码提取
// 组别：C/C++ B 组
// 洛谷 P16797  https://www.luogu.com.cn/problem/P16797
// 题意：数字串 S 的每个非空连续子串按十进制数值计数（前导零不影响数值，全零子串数值为 0），
//       起止位置不同即视为不同方案；M 次询问 [l, r] 内的方案数。
// 做法：询问上界 r_i ≤ 100000，只需统计数值 0..100000 的子串个数。
//       - 全零子串：按连续 0 段长度 L，贡献 L(L+1)/2 个，计入 freq[0]；
//       - 非零起点：向右扩展，数值超过 100000 即停止（更长只会更大）；
//       - 带前导零的子串：对每个零段，枚举段内起点，从其后第一个非零位开始扩展计数。
//       最后对 freq 做前缀和，询问即区间差分。
// 复杂度：O(N·D + M)，D 为超过上界前的数位长度（≤6）。
#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const int V = 100000;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;
    string S;
    cin >> S;

    vector<ll> freq(V + 1, 0);

    // 全零子串：每个极大零段长度 L 贡献 L(L+1)/2 个方案。
    for (int i = 0; i < N;) {
        if (S[i] == '0') {
            int j = i;
            while (j < N && S[j] == '0') ++j;
            ll L = j - i;
            freq[0] += L * (L + 1) / 2;
            i = j;
        } else {
            ++i;
        }
    }

    // 非零数字开头的子串：向右扩展，数值超过上界即停止。
    for (int i = 0; i < N; ++i) {
        if (S[i] == '0') continue;
        ll v = 0;
        for (int j = i; j < N; ++j) {
            v = v * 10 + (S[j] - '0');
            if (v > V) break;
            ++freq[v];
        }
    }

    // 前导零开头的子串：零段内每个起点，从其后第一个非零位开始扩展。
    for (int i = 0; i < N;) {
        if (S[i] != '0') { ++i; continue; }
        int j = i;
        while (j < N && S[j] == '0') ++j;
        if (j < N) {
            for (int z = i; z < j; ++z) {
                ll v = 0;
                for (int k = j; k < N; ++k) {
                    v = v * 10 + (S[k] - '0');
                    if (v > V) break;
                    ++freq[v];
                }
            }
        }
        i = j;
    }

    for (int i = 1; i <= V; ++i) freq[i] += freq[i - 1];

    while (M--) {
        int l, r;
        cin >> l >> r;
        ll ans = freq[r] - (l > 0 ? freq[l - 1] : 0);
        cout << ans << '\n';
    }
    return 0;
}
