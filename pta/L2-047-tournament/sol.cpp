#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int k;
    cin >> k;
    int n = 1 << k;

    vector<int> lose(2 * n, 0), mx(2 * n, 0), win(2 * n, 0);

    for (int i = 1; i <= k; ++i) {
        int cnt = 1 << (k - i);
        int start = cnt;
        for (int j = 0; j < cnt; ++j) cin >> lose[start + j];
    }

    int w;
    cin >> w;

    for (int v = n - 1; v >= 1; --v) {
        mx[v] = max({lose[v], mx[2 * v], mx[2 * v + 1]});
    }

    bool ok = true;
    win[1] = w;

    for (int v = 1; v < n && ok; ++v) {
        int W = win[v], L = lose[v];

        if (W < L || mx[v] > W) {
            ok = false;
            break;
        }

        if (W == L) {
            win[2 * v] = win[2 * v + 1] = W;
        } else {
            bool leftCanBeLow = (mx[2 * v] <= L);
            bool rightCanBeLow = (mx[2 * v + 1] <= L);

            if (leftCanBeLow && rightCanBeLow) {
                win[2 * v] = L;
                win[2 * v + 1] = W;
            } else if (leftCanBeLow) {
                win[2 * v] = L;
                win[2 * v + 1] = W;
            } else if (rightCanBeLow) {
                win[2 * v] = W;
                win[2 * v + 1] = L;
            } else {
                ok = false;
            }
        }
    }

    if (!ok) {
        cout << "No Solution\n";
        return 0;
    }

    for (int i = n; i < 2 * n; ++i) {
        if (i > n) cout << ' ';
        cout << win[i];
    }
    cout << '\n';

    return 0;
}
