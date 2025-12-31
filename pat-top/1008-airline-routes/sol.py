# 1008 Airline Routes
# A 与 B 可往返 <=> 同属一个强连通分量。迭代 Tarjan（显式栈），O(N + M + K)。
import sys


def main() -> None:
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    pos = 0
    n = int(data[pos]); pos += 1
    m = int(data[pos]); pos += 1

    head = [-1] * (n + 1)
    nxt = [0] * m
    to = [0] * m
    for i in range(m):
        u = int(data[pos]); v = int(data[pos + 1]); pos += 2
        to[i] = v
        nxt[i] = head[u]
        head[u] = i

    disc = [0] * (n + 1)
    low = [0] * (n + 1)
    comp = [0] * (n + 1)
    cur = head[:]                     # 每个结点下一条待处理的出边
    onstk = bytearray(n + 1)
    stk = []                          # Tarjan 栈
    cs = []                           # 模拟递归栈
    timer = 0
    ncomp = 0

    for s in range(1, n + 1):
        if disc[s]:
            continue
        cs.append(s)
        timer += 1
        disc[s] = low[s] = timer
        stk.append(s)
        onstk[s] = 1
        while cs:
            u = cs[-1]
            e = cur[u]
            if e != -1:
                cur[u] = nxt[e]
                v = to[e]
                if not disc[v]:
                    timer += 1
                    disc[v] = low[v] = timer
                    stk.append(v)
                    onstk[v] = 1
                    cs.append(v)
                elif onstk[v] and disc[v] < low[u]:
                    low[u] = disc[v]
            else:
                cs.pop()
                if cs:
                    p = cs[-1]
                    if low[u] < low[p]:
                        low[p] = low[u]
                if low[u] == disc[u]:
                    ncomp += 1
                    while True:
                        w = stk.pop()
                        onstk[w] = 0
                        comp[w] = ncomp
                        if w == u:
                            break

    k = int(data[pos]); pos += 1
    out = []
    for _ in range(k):
        u = int(data[pos]); v = int(data[pos + 1]); pos += 2
        out.append("Yes\n" if comp[u] == comp[v] else "No\n")
    sys.stdout.write("".join(out))


main()
