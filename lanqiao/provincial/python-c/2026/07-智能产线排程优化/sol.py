# 蓝桥杯 2026 省赛 Python C 组 · G · 智能产线排程优化
# 算法：EDD（按交付期限升序）+ 二维背包 DP，dp[t1][t2] = 两条线累计加工时间恰为 t1、t2 时的最大收益。
#      纯 Python 逐格更新是 O(N·D²) ≈ 2×10⁸ 次转移，必然超时；这里把 dp 的每一行
#      （固定 t1、t2 从 0 到 max_d）压成一个大整数，每格占 W=22 bit：
#        · 「t2 += p」= 整行左移 p*W 位（截掉 t2 > d 的格子）；
#        · 「逐格取最大」= SWAR：(a|守卫位) - b 取符号位后展开成整格掩码，再异或选择；
#        · 「逐格加收益 r」= 加上 r 在每个格位重复的常量（每格留 1 bit 守卫位，不会进位）。
#      于是每单每行只要常数次大整数位运算，整体约 N×D 次，极限数据（N=200、d=1000）约 2.6 s。
import sys

W = 22                     # 每格位宽：利润 ≤ 200×10000 = 2e6 < 2^21，最高位留守卫位
GUARD = 1 << (W - 1)
MASK = (1 << W) - 1
SH = W - 1


def main() -> None:
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n = int(data[0])
    jobs = []
    mx = 0
    k = 1
    for _ in range(n):
        p = int(data[k]); d = int(data[k + 1]); r = int(data[k + 2])
        k += 3
        jobs.append((d, p, r))
        if d > mx:
            mx = d
    jobs.sort()                        # EDD：按交付期限升序

    nf = mx + 1
    ONES = 0
    HALL = 0
    for i in range(nf):
        ONES |= 1 << (W * i)
        HALL |= GUARD << (W * i)

    rows = [0] * nf
    pref = 0
    last = nf - 1
    for d, p, r in jobs:
        ccm = (1 << (W * (d + 1))) - 1        # 预算上限 d
        cm = ccm ^ ((1 << (W * (p if p < nf else nf))) - 1)   # t2 < p 的格子放不下
        ps = p * W
        R = r * ONES
        lim = last
        top = d if d < lim else lim
        new = [0] * nf
        src = rows
        # ① t1 < p：只能用 B 线或放弃
        for t1 in range(0, p if p <= lim else lim + 1):
            cur = src[t1]
            cb = ((cur << ps) + R) & cm
            s = ((cur | HALL) - cb) & HALL
            new[t1] = cb ^ ((cur ^ cb) & (s - (s >> SH)))
        # ② p ≤ t1 ≤ d：B 线 / A 线 / 放弃
        for t1 in range(p, top + 1):
            cur = src[t1]
            cb = ((cur << ps) + R) & cm
            s = ((cur | HALL) - cb) & HALL
            best = cb ^ ((cur ^ cb) & (s - (s >> SH)))
            ca = src[t1 - p] + R
            s = ((ca | HALL) - best) & HALL
            new[t1] = best ^ ((ca ^ best) & (s - (s >> SH)))
        # ③ d < t1 ≤ lim：这一单不能上 A 线
        for t1 in range(top + 1, lim + 1):
            cur = src[t1]
            cb = ((cur << ps) + R) & cm
            s = ((cur | HALL) - cb) & HALL
            new[t1] = cb ^ ((cur ^ cb) & (s - (s >> SH)))
        rows = new
        pref += p

    best = 0
    for row in rows:
        x = row
        kk = 1
        sft = W
        while kk < nf:
            b = x >> sft
            if b:
                s = ((x | HALL) - b) & HALL
                x = b ^ ((x ^ b) & (s - (s >> SH)))
            kk <<= 1
            sft <<= 1
        v = x & MASK
        if v > best:
            best = v
    sys.stdout.write(str(best) + "\n")


if __name__ == "__main__":
    main()
