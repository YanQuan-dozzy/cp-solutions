import sys


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    pos = 0
    n = int(data[pos]); pos += 1
    m = int(data[pos]); pos += 1

    adj = [[] for _ in range(n)]
    for _ in range(m):
        a = int(data[pos]); b = int(data[pos + 1]); pos += 2
        adj[a].append(b)
        adj[b].append(a)

    k = int(data[pos]); pos += 1
    queries = [int(data[pos + i]) for i in range(k)]

    dead = [False] * n

    def count_comps():
        vis = [False] * n
        comps = 0
        for s in range(n):
            if dead[s] or vis[s]:
                continue
            comps += 1
            vis[s] = True
            stack = [s]
            while stack:
                u = stack.pop()
                for v in adj[u]:
                    if not dead[v] and not vis[v]:
                        vis[v] = True
                        stack.append(v)
        return comps

    prev = count_comps()
    alive = n
    out = []
    for c in queries:
        dead[c] = True
        alive -= 1
        now = count_comps()
        if now > prev:
            out.append("Red Alert: City %d is lost!" % c)
        else:
            out.append("City %d is lost." % c)
        prev = now
        if alive == 0:
            out.append("Game Over.")
    sys.stdout.write("\n".join(out) + ("\n" if out else ""))


main()
