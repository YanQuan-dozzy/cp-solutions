# 1010 Lehmer Code
# 从右往左扫描，树状数组（手写）维护右侧已出现元素的名次，L_i = query(rank_i - 1)。
# 名次用排序 + bisect 离散化。O(n log n)。
import sys
from bisect import bisect_left


def main() -> None:
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n = int(data[0])
    a = [int(x) for x in data[1:1 + n]]

    vals = sorted(a)
    rank = [0] * n
    for i in range(n):
        rank[i] = bisect_left(vals, a[i]) + 1

    tree = [0] * (n + 1)
    L = [0] * n
    for i in range(n - 1, -1, -1):
        k = rank[i] - 1
        s = 0
        while k > 0:
            s += tree[k]
            k -= k & (-k)
        L[i] = s
        k = rank[i]
        while k <= n:
            tree[k] += 1
            k += k & (-k)

    sys.stdout.write(" ".join(map(str, L)) + "\n")


main()
