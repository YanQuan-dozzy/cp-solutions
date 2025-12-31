# 蓝桥杯 2024 省赛 Python B 组 · C · 连连看
# 算法：按两条对角线方向分别统计同值格子对数（有序对）；复杂度 O(n·m)
import sys


def main() -> None:
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n, m = int(data[0]), int(data[1])
    a = [[0] * m for _ in range(n)]
    p = 2
    for i in range(n):
        row = a[i]
        for j in range(m):
            row[j] = int(data[p])
            p += 1

    ans = 0
    # 方向一：i - j 相同（主对角线方向）
    for k in range(-(m - 1), n):
        cnt = {}
        for i in range(max(0, k), min(n - 1, m - 1 + k) + 1):
            v = a[i][i - k]
            cnt[v] = cnt.get(v, 0) + 1
        for c in cnt.values():
            ans += c * (c - 1)          # 有序对，所以是 c*(c-1) 而不是 C(c,2)
    # 方向二：i + j 相同（副对角线方向）
    for s in range(n + m - 1):
        cnt = {}
        for i in range(max(0, s - (m - 1)), min(n - 1, s) + 1):
            v = a[i][s - i]
            cnt[v] = cnt.get(v, 0) + 1
        for c in cnt.values():
            ans += c * (c - 1)
    print(ans)


if __name__ == "__main__":
    main()
