# 蓝桥杯 2026 省赛 Python A 组 · G · 魔法骰子
# 算法：E[L] = Σ_{k=1..n} P(L ≥ k) = Σ (1 − P(无 k 连 6))；对每个 k 用前缀 DP 求 P(无 k 连 6)，
#       转移用滚动和把每次 O(k) 降到 O(1)；总复杂度 O(n²)
import sys


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n = int(data[0])
    p6 = float(data[6])           # 只有 p_6 有用
    q = 1.0 - p6

    ans = 0.0
    f = [0.0] * (n + 1)
    for k in range(1, n + 1):
        # f[i] = P(前 i 次中不含 k 个连续 6)
        f[0] = 1.0
        S = 1.0                   # S_i = Σ_{t=0}^{min(k-1,i-1)} p6^t * f[i-1-t]
        p6i = 1.0                 # p6^i
        p6k = p6 ** k
        for i in range(1, n + 1):
            p6i *= p6
            f[i] = q * S + (p6i if i <= k - 1 else 0.0)
            # S_{i+1} = f[i] + p6*S_i − (i >= k ? p6^k * f[i-k] : 0)
            S = f[i] + p6 * S - (p6k * f[i - k] if i >= k else 0.0)
        ans += 1.0 - f[n]
    print("%.2f" % ans)


if __name__ == "__main__":
    main()
