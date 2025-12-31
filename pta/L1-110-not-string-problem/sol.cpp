#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<int> cur(N);
    for (int i = 0; i < N; ++i) cin >> cur[i];
    while (M--) {
        int type;
        cin >> type;
        if (type == 1) {
            int L1; cin >> L1;
            vector<int> pat(L1);
            for (int i = 0; i < L1; ++i) cin >> pat[i];
            int L2; cin >> L2;
            vector<int> rep(L2);
            for (int i = 0; i < L2; ++i) cin >> rep[i];
            int nl = (int)cur.size();
            int pos = -1;
            if (L1 <= nl) {
                vector<int> fail(L1, 0);                 // KMP 失配函数
                for (int i = 1; i < L1; ++i) {
                    int j = fail[i - 1];
                    while (j > 0 && pat[i] != pat[j]) j = fail[j - 1];
                    if (pat[i] == pat[j]) ++j;
                    fail[i] = j;
                }
                int j = 0;
                for (int i = 0; i < nl; ++i) {
                    while (j > 0 && cur[i] != pat[j]) j = fail[j - 1];
                    if (cur[i] == pat[j]) ++j;
                    if (j == L1) { pos = i - L1 + 1; break; }   // 最左一次出现
                }
            }
            if (pos != -1) {
                vector<int> nxt;
                nxt.reserve(nl - L1 + L2);
                nxt.insert(nxt.end(), cur.begin(), cur.begin() + pos);
                nxt.insert(nxt.end(), rep.begin(), rep.end());
                nxt.insert(nxt.end(), cur.begin() + pos + L1, cur.end());
                cur.swap(nxt);
            }
        } else if (type == 2) {
            vector<int> nxt;
            int nl = (int)cur.size();
            if (nl > 0) nxt.reserve(2 * nl - 1);
            for (int i = 0; i < nl; ++i) {
                nxt.push_back(cur[i]);
                if (i + 1 < nl && ((cur[i] + cur[i + 1]) % 2 == 0))
                    nxt.push_back((cur[i] + cur[i + 1]) / 2);
            }
            cur.swap(nxt);
        } else {
            int l, r; cin >> l >> r;
            reverse(cur.begin() + l - 1, cur.begin() + r);
        }
    }
    for (size_t i = 0; i < cur.size(); ++i) { if (i) cout << ' '; cout << cur[i]; }
    cout << '\n';
    return 0;
}
