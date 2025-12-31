// 蓝桥杯 2024 国赛 研究生组 · B · 床底取牌（结果填空）
// 目标：2 张 a，l/n/q/i/o 各 1 张；六种字母各 5 张共 30 张。
// 最坏情况（取了尽量多张仍凑不齐）：
//   - 缺某一种稀有字母：其余 5 种各 5 张，共 25 张；
//   - a 只摸到 1 张：1 + 5×5 = 26 张。
// 失败上限 26 张，再取 1 张必然成功，故最少取 27 张保证凑齐。
// 代码内另用枚举所有失败计数向量的方式独立核对最坏张数。
#include <bits/stdc++.h>
using namespace std;

int main() {
    // 路径一：抽屉原理
    int worstByMissing = 5 * 5;          // 缺一种稀有字母
    int worstByALack = 1 + 5 * 5;        // a 不足 2 张
    int ans1 = max(worstByMissing, worstByALack) + 1;

    // 路径二：枚举六种字母各自 0..5 张的失败组合，取最大张数
    int worst = 0;
    for (int l = 0; l <= 5; ++l)
        for (int a = 0; a <= 5; ++a)
            for (int n = 0; n <= 5; ++n)
                for (int q = 0; q <= 5; ++q)
                    for (int i = 0; i <= 5; ++i)
                        for (int o = 0; o <= 5; ++o) {
                            bool fail = (a < 2) || (!l || !n || !q || !i || !o);
                            if (fail) worst = max(worst, l + a + n + q + i + o);
                        }
    int ans2 = worst + 1;

    cout << ans1 << "\n";  // 27（ans2 同为 27，两条路径互证）
    return 0;
}
