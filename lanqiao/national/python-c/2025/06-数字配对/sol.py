# 蓝桥杯 2025 国赛 Python C 组 · F · 数字配对
# 最多取多少对 (i,j)，i<j 且 a_j = a_i + 1，每个数至多使用一次。
# 把每个值出现的下标按升序存入桶；相邻值 v 与 v+1 的桶之间用双指针从最右侧
# 尚未配对的下标向左匹配：若 v 的下标仍小于 v+1 的下标就配成一对，否则左移 v 侧指针。
# 按值从小到大处理，桶内右侧先被左侧相邻值消耗，剩余前缀再与右侧相邻值匹配。
# 交换论证可消去交叉匹配，该贪心即最大匹配。复杂度 O(n + U log U)，U 为不同值个数。
import sys


def main() -> None:
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    buckets = {}
    for idx in range(n):
        x = int(data[idx + 1])
        buckets.setdefault(x, []).append(idx)

    right = {v: len(b) - 1 for v, b in buckets.items()}
    ans = 0
    for v in sorted(buckets):
        if v + 1 not in buckets:
            continue
        bv = buckets[v]
        bv1 = buckets[v + 1]
        i, j = right[v], right[v + 1]
        while i >= 0 and j >= 0:
            if bv[i] < bv1[j]:
                ans += 1
                i -= 1
                j -= 1
            else:
                i -= 1
        right[v], right[v + 1] = i, j

    print(ans)


if __name__ == "__main__":
    main()
