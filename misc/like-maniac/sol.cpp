#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<string> name(n);
    vector<int> distinct(n), total(n);
    for (int i = 0; i < n; ++i) {
        char buf[16];
        int k;
        scanf("%15s %d", buf, &k);
        name[i] = buf;
        total[i] = k;
        unordered_set<int> s;
        for (int j = 0; j < k; ++j) {
            int x;
            scanf("%d", &x);
            s.insert(x);
        }
        distinct[i] = (int)s.size();
    }
    vector<int> ord(n);
    iota(ord.begin(), ord.end(), 0);
    sort(ord.begin(), ord.end(), [&](int a, int b) {
        if (distinct[a] != distinct[b]) return distinct[a] > distinct[b];
        // 平均值升序：total[a]/distinct[a] < total[b]/distinct[b]
        return (long long)total[a] * distinct[b] < (long long)total[b] * distinct[a];
    });
    for (int i = 0; i < 3; ++i) {
        if (i) printf(" ");
        if (i < n) printf("%s", name[ord[i]].c_str());
        else printf("-");
    }
    printf("\n");
    return 0;
}
