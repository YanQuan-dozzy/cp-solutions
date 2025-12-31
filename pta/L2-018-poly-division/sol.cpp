#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

static void printPoly(const map<ll,double>& p) {
    vector<pair<ll,double>> terms;
    for (auto it = p.rbegin(); it != p.rend(); ++it) {
        if (fabs(it->second) < 0.05) continue; // 舍入后为 0.0，省略
        terms.push_back({it->first, it->second});
    }
    if (terms.empty()) { printf("0 0 0.0\n"); return; }
    printf("%d", (int)terms.size());
    for (auto& t : terms) printf(" %lld %.1f", t.first, t.second);
    printf("\n");
}

int main() {
    int na;
    if (scanf("%d", &na) != 1) return 0;
    map<ll,double> a;
    for (int i = 0; i < na; ++i) {
        ll e, c;
        scanf("%lld %lld", &e, &c);
        a[e] = (double)c;
    }
    int nb;
    scanf("%d", &nb);
    map<ll,double> b;
    for (int i = 0; i < nb; ++i) {
        ll e, c;
        scanf("%lld %lld", &e, &c);
        b[e] = (double)c;
    }

    ll degB = b.rbegin()->first;
    double leadB = b.rbegin()->second;

    map<ll,double> q;
    while (!a.empty()) {
        ll e = a.rbegin()->first;
        if (e < degB) break;
        double c = a[e] / leadB;
        q[e - degB] += c;
        ll sh = e - degB;
        for (auto& kv : b) {
            ll ne = kv.first + sh;
            a[ne] -= c * kv.second;
        }
        a.erase(e); // 显式消去最高次，防浮点残差
    }

    printPoly(q);
    printPoly(a);
    return 0;
}
