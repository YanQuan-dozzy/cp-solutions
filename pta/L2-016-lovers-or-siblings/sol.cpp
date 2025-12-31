#include <bits/stdc++.h>
using namespace std;

static unordered_map<int, int> dad, mom;
static unordered_map<int, char> sex;

static void collect(int x, int depth, unordered_set<int> &s) {
    if (x == -1 || depth > 4) return;
    s.insert(x);
    auto it = dad.find(x);
    if (it != dad.end()) collect(it->second, depth + 1, s);
    auto jt = mom.find(x);
    if (jt != mom.end()) collect(jt->second, depth + 1, s);
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 0; i < n; ++i) {
        int id, f, m;
        char g;
        scanf("%d %c %d %d", &id, &g, &f, &m);
        sex[id] = g;
        dad[id] = f;
        mom[id] = m;
        if (f != -1 && !sex.count(f)) sex[f] = 'M';
        if (m != -1 && !sex.count(m)) sex[m] = 'F';
    }
    int k;
    scanf("%d", &k);
    while (k--) {
        int a, b;
        scanf("%d %d", &a, &b);
        if (sex[a] == sex[b]) { puts("Never Mind"); continue; }
        unordered_set<int> sa, sb;
        collect(a, 0, sa);
        collect(b, 0, sb);
        bool share = false;
        for (int x : sa)
            if (sb.count(x)) { share = true; break; }
        puts(share ? "No" : "Yes");
    }
    return 0;
}
