#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m, k;
    if (scanf("%d %d %d", &n, &m, &k) != 3) return 0;
    while (k--) {
        vector<int> a(n);
        for (int i = 0; i < n; ++i) scanf("%d", &a[i]);
        vector<int> st;
        int nxt = 1;
        bool ok = true;
        for (int v : a) {
            if (v == nxt) {
                ++nxt;
                while (!st.empty() && st.back() == nxt) { st.pop_back(); ++nxt; }
            } else {
                if ((int)st.size() >= m) { ok = false; break; }
                st.push_back(v);
            }
        }
        puts((ok && nxt == n + 1) ? "YES" : "NO");
    }
    return 0;
}
