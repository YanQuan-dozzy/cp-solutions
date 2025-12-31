# 蓝桥杯 2025 省赛 Python A 组 · G · 登山
# 算法：四种走法两两互逆 ⇒ 可达关系是等价关系，用并查集合并「左侧最大 > 右侧最小」的相邻格，取连通块最大高度；复杂度 O(nm α)
import sys


def main():
    data = sys.stdin.buffer.read().split()
    n, m = int(data[0]), int(data[1])
    total = n * m
    a = list(map(int, data[2:2 + total]))

    par = list(range(total))

    def find(x):
        while par[x] != x:
            par[x] = par[par[x]]
            x = par[x]
        return x

    def union(x, y):
        x = find(x)
        y = find(y)
        if x != y:
            par[x] = y

    suf = [0] * (m if m > n else n)

    # 行内：j 与 j+1 连通 ⇔ max(a[0..j]) > min(a[j+1..m-1])
    for i in range(n):
        base = i * m
        suf[m - 1] = a[base + m - 1]
        for j in range(m - 2, -1, -1):
            v = a[base + j]
            w = suf[j + 1]
            suf[j] = v if v < w else w
        pre = a[base]
        for j in range(m - 1):
            v = a[base + j]
            if v > pre:
                pre = v
            if pre > suf[j + 1]:
                union(base + j, base + j + 1)

    # 列内同理
    for j in range(m):
        suf[n - 1] = a[(n - 1) * m + j]
        for i in range(n - 2, -1, -1):
            v = a[i * m + j]
            w = suf[i + 1]
            suf[i] = v if v < w else w
        pre = a[j]
        for i in range(n - 1):
            v = a[i * m + j]
            if v > pre:
                pre = v
            if pre > suf[i + 1]:
                union(i * m + j, (i + 1) * m + j)

    comp_max = [0] * total
    for i in range(total):
        r = find(i)
        if a[i] > comp_max[r]:
            comp_max[r] = a[i]

    s = 0
    for i in range(total):
        s += comp_max[find(i)]

    q, rem = divmod(s, total)
    d = (rem * 2000000 + total) // (2 * total)      # 四舍五入到 6 位小数
    if d == 1000000:
        q += 1
        d = 0
    print(f"{q}.{d:06d}")


if __name__ == "__main__":
    main()
