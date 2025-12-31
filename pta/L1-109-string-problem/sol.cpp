#include <bits/stdc++.h>
using namespace std;

int main() {
    string S;
    cin >> S;
    long long w[26];
    for (int i = 0; i < 26; ++i) cin >> w[i];
    long long cnt[26] = {0};
    for (char c : S) ++cnt[c - 'a'];
    long long score = 0;
    for (int i = 0; i < 26; ++i) score += cnt[i] * w[i];
    for (int i = 0; i < 26; ++i) {
        if (i) cout << ' ';
        cout << cnt[i];
    }
    cout << '\n' << score << '\n';
    return 0;
}
