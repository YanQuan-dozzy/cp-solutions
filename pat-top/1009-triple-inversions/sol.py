# 1009 Triple Inversions
# 枚举中间元素 j：L[j] = 左边比 a[j] 大的个数，R[j] = 右边比 a[j] 小的个数。
# 两遍树状数组（手写数组版 BIT），O(n log n)。
import sys


def main() -> None:
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n = int(data[0])
    a = [0] * (n + 1)
    for i in range(1, n + 1):
        a[i] = int(data[i])

    bit = [0] * (n + 1)
    L = [0] * (n + 1)

    for j in range(1, n + 1):
        x = a[j]
        s = 0
        i = x
        while i > 0:
            s += bit[i]
            i -= i & (-i)
        L[j] = (j - 1) - s
        i = x
        while i <= n:
            bit[i] += 1
            i += i & (-i)

    for i in range(n + 1):
        bit[i] = 0
    ans = 0
    for j in range(n, 0, -1):
        x = a[j]
        s = 0
        i = x - 1
        while i > 0:
            s += bit[i]
            i -= i & (-i)
        ans += L[j] * s
        i = x
        while i <= n:
            bit[i] += 1
            i += i & (-i)

    sys.stdout.write(str(ans) + "\n")


main()
