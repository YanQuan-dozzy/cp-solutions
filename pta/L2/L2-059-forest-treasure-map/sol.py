import sys

INF = 2 ** 31 - 1


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n = int(data[0])
    p = 1
    wt = [0] * n
    child = [[] for _ in range(n)]
    for i in range(1, n):
        j = int(data[p])
        s = int(data[p + 1])
        p += 2
        wt[i] = s
        child[j].append(i)

    bottle = [0] * n
    bottle[0] = INF
    stk = [0]
    while stk:
        u = stk.pop()
        bu = bottle[u]
        for v in child[u]:
            w = wt[v]
            bottle[v] = bu if bu < w else w
            stk.append(v)

    best = -1
    ans = []
    for i in range(1, n):
        if not child[i]:
            if bottle[i] > best:
                best = bottle[i]
                ans = [i]
            elif bottle[i] == best:
                ans.append(i)

    sys.stdout.write("%d\n" % best)
    sys.stdout.write(" ".join(map(str, ans)) + "\n")


main()
