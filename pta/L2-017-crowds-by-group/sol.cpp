#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    vector<long long> a(N);
    for (int i = 0; i < N; ++i) {
        cin >> a[i];
    }

    sort(a.begin(), a.end());

    int n2 = N / 2;       // 内向型，人数较少或相等
    int n1 = N - n2;      // 外向型，人数较多或相等

    long long sumLow = 0, sumHigh = 0;

    for (int i = 0; i < n2; ++i) {
        sumLow += a[i];
    }

    for (int i = n2; i < N; ++i) {
        sumHigh += a[i];
    }

    cout << "Outgoing #: " << n1 << '\n';
    cout << "Introverted #: " << n2 << '\n';
    cout << "Diff = " << sumHigh - sumLow << '\n';

    return 0;
}
