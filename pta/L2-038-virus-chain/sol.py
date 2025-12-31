import sys


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    pos = 0
    n = int(data[pos]); pos += 1

    graph = [None] * n
    indeg = [0] * n
    for i in range(n):
        k = int(data[pos]); pos += 1
        kids = [int(x) for x in data[pos:pos + k]]
        pos += k
        graph[i] = kids
        for v in kids:
            indeg[v] += 1

    root = 0
    for i in range(n):
        if indeg[i] == 0:
            root = i
            break

    order = []
    st = [root]
    while st:
        u = st.pop()
        order.append(u)
        st.extend(graph[u])

    h = [1] * n
    nxt = [-1] * n
    for u in reversed(order):
        best_h = 0
        best_v = -1
        for v in graph[u]:
            if h[v] > best_h or (h[v] == best_h and v < best_v):
                best_h = h[v]
                best_v = v
        h[u] = best_h + 1
        nxt[u] = best_v

    path = []
    u = root
    while u != -1:
        path.append(u)
        u = nxt[u]
    sys.stdout.write("%d\n%s\n" % (h[root], " ".join(str(x) for x in path)))


main()
