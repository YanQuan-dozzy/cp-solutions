import sys
from collections import deque


def main():
    data = sys.stdin.buffer.read().split()
    if len(data) < 3:
        return
    pos = 0
    n = int(data[pos]); m = int(data[pos + 1]); k = int(data[pos + 2]); pos += 3

    adj = [[] for _ in range(n + 1)]
    for _ in range(m):
        a = int(data[pos]); b = int(data[pos + 1]); pos += 2
        adj[a].append(b)
        adj[b].append(a)

    out = []
    for _ in range(k):
        s = int(data[pos]); pos += 1
        dist = [-1] * (n + 1)
        dist[s] = 0
        dq = deque([s])
        mx = 0
        ans = 0
        while dq:
            u = dq.popleft()
            du = dist[u] + 1
            for v in adj[u]:
                if dist[v] != -1:
                    continue
                dist[v] = du
                dq.append(v)
                if du > mx:
                    mx = du
                    ans = v
                elif du == mx and v < ans:
                    ans = v
        out.append(str(0 if mx == 0 else ans))

    sys.stdout.write("\n".join(out) + "\n")


main()
