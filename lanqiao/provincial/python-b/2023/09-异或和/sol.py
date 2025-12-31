# 蓝桥杯 2023 省赛 Python B 组 · I · 异或和
# 子树点权异或 + 单点改值：Euler 序把子树变成连续区间，树状数组维护区间异或。
import sys


def main():
    data = sys.stdin.buffer.read().split()
    n = int(data[0]); m = int(data[1])
    a = [0] * (n + 1)
    for i in range(1, n + 1):
        a[i] = int(data[i + 1])            # data[0]=n, data[1]=m, 之后是 a[1..n]

    adj = [[] for _ in range(n + 1)]
    p = n + 2                              # 边从第 n+2 个 token 开始
    for _ in range(n - 1):
        u = int(data[p]); v = int(data[p + 1]); p += 2
        adj[u].append(v)
        adj[v].append(u)

    # 迭代 DFS 求 Euler 序
    tin = [0] * (n + 1)
    tout = [0] * (n + 1)
    timer = 0
    order = []
    stack = [(1, 0, 0)]        # (node, parent, state) state 0=进入 1=退出
    while stack:
        u, fa, st = stack.pop()
        if st == 0:
            timer += 1
            tin[u] = timer
            order.append(u)
            stack.append((u, fa, 1))
            for v in adj[u]:
                if v != fa:
                    stack.append((v, u, 0))
        else:
            tout[u] = timer

    euler = [0] * (timer + 1)
    for i, u in enumerate(order, 1):
        euler[i] = a[u]

    bit = [0] * (timer + 1)

    def add(i, val):
        while i <= timer:
            bit[i] ^= val
            i += i & -i

    def pref(i):
        r = 0
        while i > 0:
            r ^= bit[i]
            i -= i & -i
        return r

    for i in range(1, timer + 1):
        add(i, euler[i])

    out = []
    for _ in range(m):
        op = int(data[p]); p += 1
        if op == 1:
            x = int(data[p]); y = int(data[p + 1]); p += 2
            add(tin[x], a[x] ^ y)
            a[x] = y
        else:
            x = int(data[p]); p += 1
            out.append(pref(tout[x]) ^ pref(tin[x] - 1))
    sys.stdout.write("\n".join(map(str, out)) + ("\n" if out else ""))


if __name__ == "__main__":
    main()
