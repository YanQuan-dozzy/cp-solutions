// L3-012 水果忍者 —— 深度优化版
//
// 与 sol.cpp 同一算法（枚举端点作基准、对斜率取交集），输出逐字节一致：
// 基准点仍是"每条线段的下端点、按输入顺序"，更新的仍是"严格更优才换"，
// 因此并列时选中的端点与基线完全相同。
//
// 基线 100% 花在内层：n = 10^4 的最坏数据要跑 n^2 ≈ 10^8 次迭代，每次都做
//   __int128 交叉相乘 + `if (dx > 0)` 的可 50/50 分支（输入乱序时必然预测失败）。
// 本版三处改动：
//   1) 斜率分子分母上界 2×10^6，交叉乘积 ≤ 4×10^12，用 int64 精确比较即可，
//      去掉 __int128（少一次 mul + 128 位比较）；
//   2) dx 的正负号改成掩码运算（Neg/取绝对值/交换分子），内层零条件分支；
//   3) 线段改 SoA（int32 x/lo/hi），工作集 120 KB 常驻 L2；交集的判空只在
//      "本线段确实收紧了区间"时做（区间只会被更新收紧），每轮省 2 次乘法。
#include <bits/stdc++.h>
using namespace std;

namespace io {

constexpr size_t BS = 1 << 16;
static char ibuf[BS];
static char* ip = ibuf;
static char* iend = ibuf;

inline bool refill() {
    size_t got = fread(ibuf, 1, BS, stdin);
    ip = ibuf;
    iend = ibuf + got;
    return got != 0;
}

inline int nextInt() {  // 坐标可负，需带符号解析；跳过非数字非负号字符
    for (;;) {
        if (ip >= iend && !refill()) return 0;
        char c = *ip;
        if ((c >= '0' && c <= '9') || c == '-') break;
        ++ip;
    }
    bool neg = false;
    if (*ip == '-') { neg = true; ++ip; }
    int v = 0;
    for (;;) {
        if (ip >= iend && !refill()) break;
        char c = *ip;
        if (c < '0' || c > '9') break;
        v = v * 10 + (c - '0');
        ++ip;
    }
    return neg ? -v : v;
}

}  // namespace io

int main() {
    int n = io::nextInt();
    if (n <= 0) return 0;

    static int xa[200005], loa[200005], hia[200005];
    bool allSameX = true;
    int commonX = 0;
    for (int i = 0; i < n; ++i) {
        int x = io::nextInt(), y1 = io::nextInt(), y2 = io::nextInt();
        if (y1 < y2) { int t = y1; y1 = y2; y2 = t; }
        xa[i] = x; loa[i] = y2; hia[i] = y1;
        if (i == 0) commonX = x;
        else if (x != commonX) allSameX = false;
    }

    static char obuf[256];
    char* w = obuf;

    if (allSameX) {
        int low = INT_MIN, high = INT_MAX;
        for (int i = 0; i < n; ++i) {
            if (loa[i] > low) low = loa[i];
            if (hia[i] < high) high = hia[i];
        }
        w += sprintf(w, "%d %d %d %d\n", commonX, low, commonX, low + 1);
        fwrite(obuf, 1, (size_t)(w - obuf), stdout);
        return 0;
    }

    for (int bi = 0; bi < n; ++bi) {
        const long long px = xa[bi], py = loa[bi];
        // 用分母 0 表示 ±∞：任何有限斜率都比它优，且不会引入溢出
        long long loN = -1, loD = 0, hiN = 1, hiD = 0;
        int loIdx = -1, hiIdx = -1;   // 只记下标，端点坐标留到最外层算（少 3 个常驻寄存器）
        bool ok = true;

        for (int j = 0; j < n; ++j) {
            const long long dx = (long long)xa[j] - px;
            const long long a = (long long)loa[j] - py;   // 下端相对高度
            const long long b = (long long)hia[j] - py;   // 上端相对高度
            if (dx == 0) {                                // 同一竖线：基准点必须落在段内
                if (a > 0 || b < 0) { ok = false; break; }
                continue;
            }
            const long long mask = -(long long)(dx < 0);   // dx<0 → 全 1
            const long long den = (dx ^ mask) - mask;      // |dx|
            // dx>0: 斜率区间 [a/den, b/den]；dx<0: [-b/den, -a/den]
            const long long cLo = (a & ~mask) | ((-b) & mask);
            const long long cHi = (b & ~mask) | ((-a) & mask);

            if (cLo * loD > loN * den) {                   // cLo > lo
                loN = cLo; loD = den; loIdx = j;
                if (hiN * loD < loN * hiD) { ok = false; break; }
            }
            if (cHi * hiD < hiN * den) {                   // cHi < hi
                hiN = cHi; hiD = den; hiIdx = j;
                if (hiN * loD < loN * hiD) { ok = false; break; }
            }
        }

        if (ok) {
            // 交集非空：支撑点取"最后一次严格收紧下界"的那条线段端点
            // （dx > 0 取下端、dx < 0 取上端），与基线的选择完全相同
            if (loIdx >= 0) {
                int yy = (xa[loIdx] > px) ? loa[loIdx] : hia[loIdx];
                w += sprintf(w, "%lld %lld %d %d\n", px, py, xa[loIdx], yy);
            } else if (hiIdx >= 0) {
                int yy = (xa[hiIdx] > px) ? hia[hiIdx] : loa[hiIdx];
                w += sprintf(w, "%lld %lld %d %d\n", px, py, xa[hiIdx], yy);
            } else {
                w += sprintf(w, "%lld %lld 0 0\n", px, py);
            }
            fwrite(obuf, 1, (size_t)(w - obuf), stdout);
            return 0;
        }
    }
    return 0;
}
