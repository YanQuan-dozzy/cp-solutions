// 蓝桥杯 2022 省赛 C/C++ A 组 B · 灭鼠先锋
//
// 题意：2×4 棋盘，两人轮流下棋，每次把 1 个棋子放进一个空格，或把 2 个棋子放进同一行
//       的相邻两个空格；把棋盘放满的一方输。问给定 4 个初始局面时先手小蓝能否获胜
//       （V 胜 / L 负），要求输出 4 个字符。
// 做法：棋盘只有 8 格，用 8 位掩码表示已占格子，记忆化搜索必胜/必败态。
//       终局（棋盘已满）对「轮到的人」是胜态 —— 因为上一手把棋盘放满，上一手输。
// 答案：VVVL。
// 复杂度：O(2^8 * 8)。
#include <bits/stdc++.h>
using namespace std;

int memo[256];

// 返回 mask 局面下「轮到的一方」是否必胜（必胜 = 对手把棋盘填满而输）
bool win(int mask) {
    int &res = memo[mask];
    if (res != -1) return res;
    if (mask == 255) return res = 1;  // 棋盘已满：上一手放满了，上一手输，当前手胜
    res = 0;
    for (int i = 0; i < 8 && !res; ++i) {
        if (mask >> i & 1) continue;
        int nm = mask | (1 << i);
        if (!win(nm)) res = 1;                       // 放一个，对手进入必败态
        if (!res && (i & 3) != 3 && !(mask >> (i + 1) & 1))
            if (!win(nm | (1 << (i + 1)))) res = 1;  // 同一行连续两格各放一个
    }
    return res;
}

int main() {
    memset(memo, -1, sizeof memo);
    // 四种初始局面（第 0 行为第一行，O 空 X 有子）：
    // XOOO/OOOO  XXOO/OOOO  OXOO/OOOO  OXXO/OOOO
    int init[4] = {0x01, 0x03, 0x02, 0x06};
    string ans;
    for (int k = 0; k < 4; ++k) ans += win(init[k]) ? 'V' : 'L';
    printf("%s\n", ans.c_str());
    return 0;
}
