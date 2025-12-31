#include <bits/stdc++.h>
using namespace std;

int main() {
    int N;
    double D;
    if (!(cin >> N >> D)) return 0;
    vector<double> stock(N), price(N);
    for (auto &x : stock) cin >> x;
    for (auto &x : price) cin >> x;
    vector<int> idx(N);
    iota(idx.begin(), idx.end(), 0);
    sort(idx.begin(), idx.end(),
         [&](int a, int b) { return price[a] / stock[a] > price[b] / stock[b]; });
    double rem = D, ans = 0;
    for (int k = 0; k < N && rem > 0; ++k) {
        int i = idx[k];
        double take = min(stock[i], rem);
        ans += take * (price[i] / stock[i]);
        rem -= take;
    }
    printf("%.2f\n", ans);
    return 0;
}
