#include <bits/stdc++.h>
using namespace std;

// 单词分析：统计出现次数最多的字母，并列时取字典序最小者
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string word;
    cin >> word;
    int cnt[26] = {0};
    for (char ch : word) ++cnt[ch - 'a'];
    int best = 0;                     // 字典序最小的最大频次字母
    for (int i = 1; i < 26; ++i)
        if (cnt[i] > cnt[best]) best = i;   // 严格大于，保证并列时留下字典序小的
    cout << char('a' + best) << '\n' << cnt[best] << '\n';
    return 0;
}
