# 蓝桥杯 2026 国赛 Python B 组 · G · 最小耗水定额
# 先把 p 从小到大排序。分步批次（人数 < k）每棵树交 max(0, p_i-d)；
# 集约批次（人数 = k）免掉批次内最低的一棵，其余按原价交。
# 排序后最优方案可按连续段划分：dp[i] 表示前 i 棵的最小耗水。
#   第 i 棵走分步：dp[i] = dp[i-1] + max(0, p_i-d)；
#   末尾 k 棵组成一个集约批次：dp[i] = min(dp[i], dp[i-k] + (段内总和 - 段内最小值))。
# 前缀和求段内总和，段内最小值即排序后段首。时间 O(n log n)，空间 O(n)。
import sys


def main() -> None:
    data = sys.stdin.buffer.read().split()
    n, k, d = map(int, data[:3])
    p = list(map(int, data[3:3 + n]))
    p.sort()

    prefix = [0] * (n + 1)
    for i in range(n):
        prefix[i + 1] = prefix[i] + p[i]

    dp = [0] * (n + 1)
    for i in range(1, n + 1):
        # 第 i 棵走分步建设
        dp[i] = dp[i - 1] + max(0, p[i - 1] - d)
        # 末尾 k 棵组成集约建设批次
        if i >= k:
            seg_sum = prefix[i] - prefix[i - k]
            full = dp[i - k] + seg_sum - p[i - k]
            if full < dp[i]:
                dp[i] = full

    print(dp[n])


if __name__ == "__main__":
    main()
