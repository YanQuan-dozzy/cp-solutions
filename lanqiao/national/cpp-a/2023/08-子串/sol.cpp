// 蓝桥杯 2023 国赛 C/C++ A 组 · H · 子串
// 统计 S 的所有不同子串中，正好出现 k 次的子串个数（k=1..|S|）。
// 后缀自动机（SAM）：每个状态代表一组 endpos 相同的子串，出现次数 = 该状态
// 的 endpos 大小；状态代表的子串个数 = len[state]-len[link[state]]。
// 先插入字符串：新建状态 cnt=1，克隆状态 cnt=0；再按 len 逆序把 cnt 沿 link 上传；
// 最后 ans[cnt[state]] += len[state]-len[link[state]]。O(n)，状态数 ≤ 2n。
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 1000005;
const int MAXS = 2 * MAXN;

int len_[MAXS], link[MAXS], cnt[MAXS];
int nxt[MAXS][26];
long long ans[MAXN];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;
    int n = s.size();

    int sz = 1, last = 0;
    link[0] = -1;
    len_[0] = 0;
    cnt[0] = 0;

    for (char ch : s) {
        int c = ch - 'a';
        int cur = sz++;
        len_[cur] = len_[last] + 1;
        cnt[cur] = 1;
        int p = last;
        while (p != -1 && nxt[p][c] == 0) {
            nxt[p][c] = cur;
            p = link[p];
        }
        if (p == -1) {
            link[cur] = 0;
        } else {
            int q = nxt[p][c];
            if (len_[p] + 1 == len_[q]) {
                link[cur] = q;
            } else {
                int clone = sz++;
                len_[clone] = len_[p] + 1;
                cnt[clone] = 0;
                memcpy(nxt[clone], nxt[q], sizeof(nxt[q]));
                link[clone] = link[q];
                while (p != -1 && nxt[p][c] == q) {
                    nxt[p][c] = clone;
                    p = link[p];
                }
                link[q] = link[cur] = clone;
            }
        }
        last = cur;
    }

    // 按 len 计数排序，得到状态的逆序排列
    vector<int> order(sz);
    vector<int> bucket(n + 1, 0);
    for (int i = 0; i < sz; ++i) bucket[len_[i]]++;
    for (int i = 1; i <= n; ++i) bucket[i] += bucket[i - 1];
    for (int i = sz - 1; i >= 0; --i) order[--bucket[len_[i]]] = i;

    // endpos 大小沿 link 上传（逆序）
    for (int i = sz - 1; i >= 0; --i) {
        int v = order[i];
        if (link[v] != -1) cnt[link[v]] += cnt[v];
    }

    for (int v = 1; v < sz; ++v) {
        ans[cnt[v]] += len_[v] - len_[link[v]];
    }

    for (int k = 1; k <= n; ++k) cout << ans[k] << "\n";
    return 0;
}
