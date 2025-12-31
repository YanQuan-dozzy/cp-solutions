# 蓝桥杯 2024 省赛 Python A 组 · H · 最大异或结点
# 与 2024 省赛研究生组 G 题同题：
# 把所有 X 插进带计数的 01 字典树；对每个 u 临时摘掉「u 自己 + 所有邻居」，查询完毕后放回。
# 字典树用 array 存子结点与计数，控制内存。
import sys
from array import array

BITS = 31


def main():
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    x = [int(v) for v in data[1:1 + n]]
    fa = [int(v) for v in data[1 + n:1 + 2 * n]]

    adj = [[] for _ in range(n)]
    for i, f in enumerate(fa):
        if f >= 0:
            adj[i].append(f)
            adj[f].append(i)

    cap = (n + 2) * (BITS + 1) + 5
    ch = [array('i', [-1]) * cap, array('i', [-1]) * cap]
    cnt = array('i', [0]) * cap
    sz = 1

    def add(v, d):
        nonlocal sz
        node = 0
        cnt[node] += d
        for b in range(BITS - 1, -1, -1):
            bit = (v >> b) & 1
            nxt = ch[bit][node]
            if nxt < 0:
                if d < 0:
                    return
                nxt = sz
                ch[bit][node] = nxt
                ch[0][nxt] = -1
                ch[1][nxt] = -1
                cnt[nxt] = 0
                sz += 1
            node = nxt
            cnt[node] += d

    def query(v):
        node = 0
        res = 0
        for b in range(BITS - 1, -1, -1):
            bit = (v >> b) & 1
            want = bit ^ 1
            nxt = ch[want][node]
            if nxt >= 0 and cnt[nxt] > 0:
                res |= 1 << b
                node = nxt
            else:
                nxt2 = ch[bit][node]
                if nxt2 >= 0 and cnt[nxt2] > 0:
                    node = nxt2
                else:
                    break
        return res

    for v in x:
        add(v, 1)

    ans = 0
    for u in range(n):
        add(x[u], -1)
        for v in adj[u]:
            add(x[v], -1)
        q = query(x[u])
        if q > ans:
            ans = q
        add(x[u], 1)
        for v in adj[u]:
            add(x[v], 1)
    print(ans)


if __name__ == "__main__":
    main()
