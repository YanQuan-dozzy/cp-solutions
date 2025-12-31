// 蓝桥杯 2020 国赛 C/C++ B 组 · J · 本质上升序列
// 做法：f[i] 表示以第 i 个字符结尾的本质不同递增子序列数；
//       s[j] < s[i] 时继承 f[j]，s[j] == s[i] 时减去 f[j] 以剔除字符序列重复。
// 复杂度：O(n^2)，n = 200；答案：3616159。
#include <bits/stdc++.h>
using namespace std;

int main() {
    string s =
        "tocyjkdzcieoiodfpbgcncsrjbhmugdnojjddhllnofawllbhf"
        "iadgdcdjstemphmnjihecoapdjjrprrqnhgccevdarufmliqij"
        "gihhfgdcmxvicfauachlifhafpdccfseflcdgjncadfclvfmad"
        "vrnaaahahndsikzssoywakgnfjjaihtniptwoulxbaeqkqhewl";

    int n = (int)s.size();
    vector<long long> f(n, 1);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < i; ++j) {
            if (s[j] < s[i]) f[i] += f[j];
            else if (s[j] == s[i]) f[i] -= f[j];
        }
    }

    long long ans = 0;
    for (int i = 0; i < n; ++i) ans += f[i];
    cout << ans << "\n";
    return 0;
}
