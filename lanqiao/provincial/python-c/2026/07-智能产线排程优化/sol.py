# 蓝桥杯 2026 省赛 Python C 组 · G · 智能产线排程优化
# 算法：按交付期限升序（EDD）依次决策每份订单「给 A / 给 B / 放弃」，dp[t1][t2] 表示两条线累计
#       加工时间为 t1、t2 时的最大收益（两线都按 EDD 顺序加工即最优）；复杂度 O(N·D²)，D = max d ≤ 1000
#       注：Python 常数较大，N=200、D=1000 时可能超时；Java/C++ 版可直接通过
import sys


def main() -> None:
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n = int(data[0])
    jobs = []
    pos = 1
    max_d = 0
    for _ in range(n):
        p, d, r = int(data[pos]), int(data[pos + 1]), int(data[pos + 2])
        pos += 3
        jobs.append((d, p, r))
        if d > max_d:
            max_d = d
    jobs.sort()                        # 按期限升序

    w = max_d + 1
    dp = [-1] * (w * w)
    dp[0] = 0
    pref = 0                           # 已处理订单的总加工时间
    for d, p, r in jobs:
        hi = min(max_d, pref)
        for t1 in range(hi, -1, -1):
            base = t1 * w
            row_a = (t1 + p) * w
            can_a = t1 + p <= d
            for t2 in range(hi, -1, -1):
                cur = dp[base + t2]
                if cur < 0:
                    continue
                nv = cur + r
                if can_a and nv > dp[row_a + t2]:
                    dp[row_a + t2] = nv
                if t2 + p <= d and nv > dp[base + t2 + p]:
                    dp[base + t2 + p] = nv
        pref += p

    print(max(dp))


if __name__ == "__main__":
    main()
