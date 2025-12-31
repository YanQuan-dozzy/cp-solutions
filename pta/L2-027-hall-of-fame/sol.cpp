#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, g, k;
    if (scanf("%d %d %d", &n, &g, &k) != 3) return 0;
    vector<string> id(n);
    vector<int> sc(n);
    long long voucher = 0;
    for (int i = 0; i < n; ++i) {
        char buf[32];
        scanf("%31s %d", buf, &sc[i]);
        id[i] = buf;
        if (sc[i] >= g) voucher += 50;
        else if (sc[i] >= 60) voucher += 20;
    }
    vector<int> ord(n);
    iota(ord.begin(), ord.end(), 0);
    sort(ord.begin(), ord.end(), [&](int a, int b) {
        if (sc[a] != sc[b]) return sc[a] > sc[b];
        return id[a] < id[b];
    });
    printf("%lld\n", voucher);
    int rank = 0;
    for (int i = 0; i < n; ++i) {
        if (i == 0 || sc[ord[i]] != sc[ord[i - 1]]) rank = i + 1;
        if (rank > k) break;
        printf("%d %s %d\n", rank, id[ord[i]].c_str(), sc[ord[i]]);
    }
    return 0;
}
