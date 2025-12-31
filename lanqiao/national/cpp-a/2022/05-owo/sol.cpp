// 蓝桥杯 2022 国赛 C/C++ A 组 · E · owo
// 题意：把前 i 个字符串按最优顺序拼接，使重叠计数下的 owo 个数最多，逐前缀输出。
// 做法：每个字符串内部的 owo 数固定；跨接缝只可能由左串后缀 + 右串前缀形成：
//       左后缀 "ow" 接右首字符 'o'，或左尾字符 'o' 接右前缀 "wo"。
//       按后缀类型(A=ow, B=o, 其他)与前缀类型(X=wo, Y=o, 其他)分类计数，
//       贪心配对额外贡献 min(A,Y)+min(B,X)，累加内部 owo 数。
// 复杂度：O(Σ|s_i|)。
// 备注：本题公开题解多为全排列暴力，题意与评测数据在洛谷存在争议；本实现为端点角色贪心，
//       大规模用例未在本地验证（见 README「验证」「坑点」）。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    long long internal = 0;
    long long tailOW = 0, tailO = 0;   // 左串后缀
    long long headWO = 0, headO = 0;    // 右串前缀

    for (int k = 0; k < n; ++k) {
        string s;
        cin >> s;
        int len = (int)s.size();

        // 字符串内部可重叠的 owo 个数
        for (int i = 2; i < len; ++i)
            if (s[i - 2] == 'o' && s[i - 1] == 'w' && s[i] == 'o') ++internal;

        // 后缀分类
        if (len >= 2 && s[len - 2] == 'o' && s[len - 1] == 'w') ++tailOW;
        else if (s[len - 1] == 'o') ++tailO;

        // 前缀分类
        if (len >= 2 && s[0] == 'w' && s[1] == 'o') ++headWO;
        else if (s[0] == 'o') ++headO;

        long long extra = min(tailOW, headO) + min(tailO, headWO);
        cout << internal + extra << '\n';
    }
    return 0;
}
