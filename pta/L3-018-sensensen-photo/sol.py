import sys
import heapq
import math


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    p = 0
    n = int(data[p]); m = int(data[p + 1]); p += 2
    g = []
    for _ in range(n):
        row = [float(int(x)) for x in data[p:p + m]]
        p += m
        g.append(row)
    x1 = int(data[p]); y1 = int(data[p + 1])
    x2 = int(data[p + 2]); y2 = int(data[p + 3])

    SQRT2M1 = math.sqrt(2.0) - 1.0
    INF = 1e100
    dx = (1, -1, 0, 0, 1, 1, -1, -1)
    dy = (0, 0, 1, -1, 1, -1, 1, -1)
    vx = x2 - x1
    vy = y2 - y1

    def dijkstra(side):
        dist = [[INF] * m for _ in range(n)]
        dist[y1][x1] = g[y1][x1]
        pq = [(g[y1][x1], y1 * m + x1)]
        push = heapq.heappush
        pop = heapq.heappop
        while pq:
            d, v = pop(pq)
            x = v % m
            y = v // m
            if d != dist[y][x]:
                continue
            gy = g[y]
            for k in range(8):
                nx = x + dx[k]
                ny = y + dy[k]
                if nx < 0 or nx >= m or ny < 0 or ny >= n:
                    continue
                if not (nx == x2 and ny == y2):
                    cr = vx * (ny - y1) - vy * (nx - x1)
                    if cr == 0:
                        continue
                    if (side == 1 and cr < 0) or (side == -1 and cr > 0):
                        continue
                nd = d + g[ny][nx]
                if k >= 4:
                    nd += (gy[x] + g[ny][nx]) * SQRT2M1
                if nd < dist[ny][nx]:
                    dist[ny][nx] = nd
                    push(pq, (nd, ny * m + nx))
        return dist[y2][x2]

    ans = dijkstra(1) + dijkstra(-1) - g[y1][x1] - g[y2][x2]
    sys.stdout.write("%.2f\n" % ans)


main()
