import sys

MOD = 1000000007


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n = int(data[0])
    r = int(data[1])

    head = [-1] * (n + 1)
    to = [0] * (2 * (n - 1) if n > 1 else 1)
    nxt = [0] * (2 * (n - 1) if n > 1 else 1)
    ecnt = 0
    idx = 2
    for _ in range(n - 1):
        u = int(data[idx]); v = int(data[idx + 1]); idx += 2
        to[ecnt] = v; nxt[ecnt] = head[u]; head[u] = ecnt; ecnt += 1
        to[ecnt] = u; nxt[ecnt] = head[v]; head[v] = ecnt; ecnt += 1

    fact = [1] * (n + 1)
    f = 1
    for i in range(1, n + 1):
        f = f * i % MOD
        fact[i] = f

    parent = [0] * (n + 1)
    depth = [0] * (n + 1)
    tin = [0] * (n + 1)
    order = [0] * (n + 1)
    childcnt = [0] * (n + 1)

    stk = [r]
    timer = 0
    depthsum = 0
    while stk:
        u = stk.pop()
        timer += 1
        tin[u] = timer
        order[timer] = u
        pu = parent[u]
        du = depth[u] + 1
        e = head[u]
        c = 0
        while e != -1:
            v = to[e]
            if v != pu:
                parent[v] = u
                depth[v] = du
                depthsum += du
                c += 1
                stk.append(v)
            e = nxt[e]
        childcnt[u] = c

    sub = [1] * (n + 1)
    for i in range(n, 1, -1):
        u = order[i]
        sub[parent[u]] += sub[u]

    P = 1
    for u in range(1, n + 1):
        P = P * fact[childcnt[u]] % MOD

    bit = [0] * (n + 1)
    A = 0
    for u in range(1, n + 1):
        l = tin[u]
        rr = l + sub[u] - 1
        s = 0
        i = rr
        while i > 0:
            s += bit[i]
            i -= i & -i
        i = l - 1
        while i > 0:
            s -= bit[i]
            i -= i & -i
        A += s
        i = l
        while i <= n:
            bit[i] += 1
            i += i & -i

    total = n * (n - 1) // 2
    B = total - depthsum
    inv2 = (MOD + 1) // 2
    ans = P * ((A % MOD + B % MOD * inv2 % MOD) % MOD) % MOD
    sys.stdout.write(str(ans) + "\n")


main()
