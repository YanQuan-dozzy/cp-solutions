#include <bits/stdc++.h>
using namespace std;

int fa[1005];
int find(int x) { while (x != fa[x]) { fa[x] = fa[fa[x]]; x = fa[x]; } return x; }
void uni(int a, int b) { a = find(a); b = find(b); if (a != b) fa[a] = b; }

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 1; i <= n; ++i) fa[i] = i;
    vector<int> firstHobby(1001, 0);
    for (int i = 1; i <= n; ++i) {
        int k;
        scanf("%d:", &k);
        for (int j = 0; j < k; ++j) {
            int h;
            scanf("%d", &h);
            if (!firstHobby[h]) firstHobby[h] = i;
            else uni(i, firstHobby[h]);
        }
    }
    vector<int> cnt(n + 1, 0);
    for (int i = 1; i <= n; ++i) ++cnt[find(i)];
    vector<int> sz;
    for (int i = 1; i <= n; ++i) if (cnt[i] > 0) sz.push_back(cnt[i]);
    sort(sz.begin(), sz.end(), greater<int>());
    printf("%d\n", (int)sz.size());
    for (size_t i = 0; i < sz.size(); ++i) {
        if (i) printf(" ");
        printf("%d", sz[i]);
    }
    printf("\n");
    return 0;
}
