#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<long long> money(n + 1, 0);
    vector<int> cnt(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        int k;
        scanf("%d", &k);
        for (int j = 0; j < k; ++j) {
            int id, p;
            scanf("%d %d", &id, &p);
            money[id] += p;
            money[i] -= p;
            ++cnt[id];
        }
    }
    vector<int> ord(n);
    iota(ord.begin(), ord.end(), 1);
    sort(ord.begin(), ord.end(), [&](int a, int b) {
        if (money[a] != money[b]) return money[a] > money[b];
        if (cnt[a] != cnt[b]) return cnt[a] > cnt[b];
        return a < b;
    });
    for (int id : ord) {
        long long v = money[id];
        long long q = v / 100;
        long long r = v % 100;
        if (r < 0) r = -r;
        printf("%d %lld.%02lld\n", id, q, r);
    }
    return 0;
}
