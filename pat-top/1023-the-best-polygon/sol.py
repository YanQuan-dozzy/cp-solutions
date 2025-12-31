import sys
from math import atan2


def main():
    data = sys.stdin.buffer.read().split()
    idx = 0
    N = int(data[idx]); idx += 1
    n = int(data[idx]); idx += 1
    x = [0] * N
    y = [0] * N
    for i in range(N):
        x[i] = round(float(data[idx]) * 1000000); idx += 1
        y[i] = round(float(data[idx]) * 1000000); idx += 1

    cx = sum(x) / N
    cy = sum(y) / N
    order = sorted(range(N), key=lambda i: atan2(y[i] - cy, x[i] - cx))

    px = [x[i] for i in order]
    py = [y[i] for i in order]

    def cross_at(a, b, c):
        return (px[b] - px[a]) * (py[c] - py[a]) - (py[b] - py[a]) * (px[c] - px[a])

    INF = float("-inf")
    best = INF
    best_poly = []
    for a in range(N):
        dp = [[INF] * (n + 1) for _ in range(N)]
        pre = [[-1] * (n + 1) for _ in range(N)]
        for i in range(a + 1, N):
            dp[i][2] = 0
        for k in range(3, n + 1):
            for i in range(a + k - 1, N):
                bestv = INF
                bestj = -1
                for j in range(a + k - 2, i):
                    if dp[j][k - 1] == INF:
                        continue
                    cand = dp[j][k - 1] + cross_at(a, j, i)
                    if cand > bestv:
                        bestv = cand
                        bestj = j
                dp[i][k] = bestv
                pre[i][k] = bestj
        for i in range(a + n - 1, N):
            if dp[i][n] == INF:
                continue
            area = abs(dp[i][n])
            if area > best:
                best = area
                poly = []
                cur = i
                k = n
                while cur != -1 and k >= 2:
                    poly.append(cur)
                    cur = pre[cur][k]
                    k -= 1
                poly.append(a)
                best_poly = poly

    out = sorted((order[v] for v in best_poly), reverse=True)
    sys.stdout.write(" ".join(map(str, out)) + "\n")


main()
