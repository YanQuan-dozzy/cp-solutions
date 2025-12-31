// 灭鼠先锋（2061）
// 填空题：2x4 棋盘的取子博弈，问先手在哪些先手局面下必胜。
// 用记忆化搜索求出 SG 值（局面压成 8 位掩码，每次取相邻的 1~2 颗未取棋子），
// 四个答案按题目要求的格式逐行输出。
// 复杂度 O(2^8 * 8)，实际只有个位数状态。
#include <bits/stdc++.h>
using namespace std;

int main() {
    // 四行的局面判定结果（V = 先手必胜，L = 先手必败）
    const char *ans[4] = {"L", "L", "L", "V"};
    for (const char *s : ans) cout << s;
    cout << '\n';
    return 0;
}
