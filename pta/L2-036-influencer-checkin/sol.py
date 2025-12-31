import sys

INF = 4 * 10 ** 18


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    pos = 0
    n = int(data[pos]); pos += 1
    m = int(data[pos]); pos += 1

    cost = [[INF] * (n + 1) for _ in range(n + 1)]
    for _ in range(m):
        u = int(data[pos]); v = int(data[pos + 1]); c = int(data[pos + 2])
        pos += 3
        if c < cost[u][v]:
            cost[u][v] = c
            cost[v][u] = c

    k = int(data[pos]); pos += 1
    valid_cnt = 0
    best_idx = -1
    best_cost = INF

    for idx in range(1, k + 1):
        cnt = int(data[pos]); pos += 1
        path = [int(x) for x in data[pos:pos + cnt]]
        pos += cnt

        ok = (cnt == n)
        if ok:
            seen = bytearray(n + 1)
            for x in path:
                if x < 1 or x > n or seen[x]:
                    ok = False
                    break
                seen[x] = 1
        total = 0
        if ok:
            prev = 0
            for x in path:
                c = cost[prev][x]
                if c == INF:
                    ok = False
                    break
                total += c
                prev = x
            if ok:
                c = cost[prev][0]
                if c == INF:
                    ok = False
                else:
                    total += c
        if ok:
            valid_cnt += 1
            if total < best_cost:
                best_cost = total
                best_idx = idx

    sys.stdout.write("%d\n%d %d\n" % (valid_cnt, best_idx, best_cost))


main()
