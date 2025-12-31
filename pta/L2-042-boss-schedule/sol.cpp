#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<pair<string, string>> v;
    v.push_back({"00:00:00", "00:00:00"});
    for (int i = 0; i < n; ++i) {
        char a[16], dash[4], b[16];
        scanf("%s %s %s", a, dash, b);
        v.push_back({a, b});
    }
    v.push_back({"23:59:59", "23:59:59"});
    sort(v.begin(), v.end());
    for (size_t i = 0; i + 1 < v.size(); ++i)
        if (v[i].second != v[i + 1].first)
            printf("%s - %s\n", v[i].second.c_str(), v[i + 1].first.c_str());
    return 0;
}
