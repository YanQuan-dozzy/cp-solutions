import sys


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    p = 0
    n = int(data[p]); p += 1
    m = int(data[p]); p += 1

    eu = [0] * m
    ev = [0] * m
    deg = [0] * (n + 2)
    for i in range(m):
        u = int(data[p]); v = int(data[p + 1]); p += 2
        eu[i] = u
        ev[i] = v
        deg[u] += 1

    head = [0] * (n + 2)
    for u in range(1, n + 1):
        head[u + 1] = head[u] + deg[u]
    adj = [0] * m
    cur = head[:]
    for i in range(m):
        adj[cur[eu[i]]] = ev[i]
        cur[eu[i]] += 1

    A = int(data[p]); B = int(data[p + 1])

    if A == B:
        sys.stdout.write("1 Yes\n")
        return

    f = [0] * (n + 1)
    canB = [0] * (n + 1)
    vis = [0] * (n + 1)
    st = []

    f[B] = 1
    canB[B] = 1
    vis[B] = 1

    ok = True
    st.append(A)
    vis[A] = 1

    while st:
        u = st[-1]
        if u > 0:
            st[-1] = -u
            for i in range(head[u], head[u + 1]):
                v = adj[i]
                if not vis[v]:
                    vis[v] = 1
                    st.append(v)
        else:
            u = -u
            st.pop()
            s = 0
            c = 0
            for i in range(head[u], head[u + 1]):
                v = adj[i]
                s += f[v]
                c |= canB[v]
            s &= 0xFFFFFFFF   # 与 C++ 的 int 回绕保持一致
            f[u] = s
            canB[u] = c
            if not c:
                ok = False

    ans = f[A]
    if ans >= 0x80000000:
        ans -= 0x100000000
    sys.stdout.write("%d %s\n" % (ans, "Yes" if ok else "No"))


main()
