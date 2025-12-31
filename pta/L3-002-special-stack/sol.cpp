#include <bits/stdc++.h>
using namespace std;

static const int MAXV = 100000;
int bit[MAXV + 2];
void add(int i, int v) { for (; i <= MAXV; i += i & -i) bit[i] += v; }
int kth(int k) {
    int idx = 0;
    int mask = 1;
    while ((mask << 1) <= MAXV) mask <<= 1;
    for (; mask; mask >>= 1) {
        int nxt = idx + mask;
        if (nxt <= MAXV && bit[nxt] < k) { idx = nxt; k -= bit[nxt]; }
    }
    return idx + 1;
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<int> st;
    st.reserve(n);
    char op[16];
    for (int i = 0; i < n; ++i) {
        scanf("%15s", op);
        if (op[1] == 'u') { // Push
            int key;
            scanf("%d", &key);
            st.push_back(key);
            add(key, 1);
        } else if (op[1] == 'o') { // Pop
            if (st.empty()) { puts("Invalid"); continue; }
            int key = st.back();
            st.pop_back();
            add(key, -1);
            printf("%d\n", key);
        } else { // PeekMedian
            if (st.empty()) { puts("Invalid"); continue; }
            int k = ((int)st.size() + 1) / 2;
            printf("%d\n", kth(k));
        }
    }
    return 0;
}
