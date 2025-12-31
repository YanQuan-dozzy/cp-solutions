# 蓝桥杯 2023 国赛 Python B 组 · E · 背包问题
# 三个背包、两种积木 A/B。dp[a] 表示装完前若干个箱子、用掉 a 件 A 时，剩余空间最多
# 还能装的 B 件数；每个箱子枚举装入的 A 件数 x，该箱 B 件数为 floor((C-x·VA)/VB)。
# 每组询问复杂度 O(箱子数 · cntA²)，箱子数固定为 3；cntA,cntB ≤ 1000。
# 优化：库存较小时把 DP 状态维换到较少的那种积木；跳过装不下任何积木的箱子；
# 内层只遍历可达状态。
import sys

NEG = -10**18


def best_for_query(caps, cnt_a, cnt_b, va, vb) -> int:
    # DP 状态维取库存较少的那种积木，减少状态数
    swap = cnt_b < cnt_a
    if swap:
        cnt_a, cnt_b = cnt_b, cnt_a
        va, vb = vb, va

    dp = [NEG] * (cnt_a + 1)
    dp[0] = 0
    for cap in caps:
        if cap < min(va, vb):
            continue
        max_x_cap = min(cnt_a, cap // va)
        b_for = [(cap - x * va) // vb for x in range(max_x_cap + 1)]
        ndp = [NEG] * (cnt_a + 1)
        for used in range(cnt_a + 1):
            base = dp[used]
            if base == NEG:
                continue
            max_x = min(cnt_a - used, max_x_cap)
            for x in range(max_x + 1):
                cand = base + b_for[x]
                s = used + x
                if cand > ndp[s]:
                    ndp[s] = cand
        dp = ndp

    ans = 0
    for a in range(cnt_a + 1):
        if dp[a] != NEG:
            ans = max(ans, a + min(cnt_b, dp[a]))
    return ans


def main() -> None:
    data = sys.stdin.buffer.read().split()
    p = 0
    T = int(data[p]); p += 1
    out = []
    for _ in range(T):
        caps = [int(data[p]), int(data[p + 1]), int(data[p + 2])]; p += 3
        cnt_a = int(data[p]); cnt_b = int(data[p + 1]); p += 2
        va = int(data[p]); vb = int(data[p + 1]); p += 2
        out.append(str(best_for_query(caps, cnt_a, cnt_b, va, vb)))
    sys.stdout.write("\n".join(out))


if __name__ == "__main__":
    main()
