import sys


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n = int(data[0])
    par = [0] * (n + 1)
    deg = [0] * (n + 1)
    root = 1
    for i in range(1, n + 1):
        p = int(data[i])
        par[i] = p
        if p == 0:
            root = i
        else:
            deg[p] += 1

    k = deg[root]
    full = True
    for i in range(1, n + 1):
        if deg[i] != 0 and deg[i] != k:
            full = False
            break

    children = [[] for _ in range(n + 1)]
    for i in range(1, n + 1):
        p = par[i]
        if p:
            children[p].append(i)   # i 递增，天然升序

    out = ["%d %s" % (k, "yes" if full else "no")]
    order = [str(root)]
    stk = [root]
    while stk:
        v = stk.pop()
        if v != root:
            order.append(str(v))
        ch = children[v]
        for j in range(len(ch) - 1, -1, -1):
            stk.append(ch[j])
    out.append(" ".join(order))
    sys.stdout.write("\n".join(out))


main()
