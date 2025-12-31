#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<int> hat(n);
    for (int i = 0; i < n; ++i) scanf("%d", &hat[i]);
    int k;
    scanf("%d", &k);
    while (k--) {
        bool wrong = false, right = false;
        for (int i = 0; i < n; ++i) {
            int g;
            scanf("%d", &g);
            if (g == 0) continue;
            if (g == hat[i]) right = true;
            else wrong = true;
        }
        puts(!wrong && right ? "Da Jiang!!!" : "Ai Ya");
    }
    return 0;
}
