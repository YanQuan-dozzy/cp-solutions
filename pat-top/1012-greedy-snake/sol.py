import sys

sys.setrecursionlimit(1000000)

N = K = 0
blocked = None
total_fruit = 0
W = 0
DR = (-1, 1, 0, 0)
DC = (0, 0, -1, 1)

memo = {}          # (hr, hc, body_bytes) -> best


def id_of(r, c):
    return (r - 1) * W + (c - 1)


def dfs(hr, hc, body, eaten):
    key = (hr, hc, body)
    v = memo.get(key)
    if v is not None:
        return v

    best = eaten
    for d in range(4):
        nr = hr + DR[d]
        nc = hc + DC[d]
        if blocked[nr][nc]:
            continue
        nid = id_of(nr, nc)
        if (body >> nid) & 1:
            continue
        nb = body
        cr, cc = nr, nc
        gained = 0
        while not blocked[cr][cc]:
            t = id_of(cr, cc)
            if (nb >> t) & 1:
                break
            nb |= 1 << t
            gained += 1
            cr += DR[d]
            cc += DC[d]
        r = dfs(cr - DR[d], cc - DC[d], nb, eaten + gained)
        if r > best:
            best = r

    memo[key] = best
    return best


def solve_board():
    best_left = 10 ** 9
    ways = 0
    for r in range(1, N - 1):
        for c in range(1, N - 1):
            if blocked[r][c]:
                continue
            memo.clear()
            body = 1 << id_of(r, c)
            left = total_fruit - dfs(r, c, body, 1)
            if left < best_left:
                best_left = left
                ways = 1
            elif left == best_left:
                ways += 1
    return best_left, ways


def main():
    global N, K, blocked, total_fruit, W
    data = sys.stdin.read().split()
    N = int(data[0])
    K = int(data[1])
    W = N - 2
    blocked = [[False] * N for _ in range(N)]
    for i in range(N):
        blocked[0][i] = blocked[N - 1][i] = True
        blocked[i][0] = blocked[i][N - 1] = True
    idx = 2
    for _ in range(K):
        x = int(data[idx]); idx += 1
        y = int(data[idx]); idx += 1
        blocked[x - 1][y - 1] = True
    total_fruit = 0
    for r in range(1, N - 1):
        for c in range(1, N - 1):
            if not blocked[r][c]:
                total_fruit += 1

    left1, ways1 = solve_board()
    sys.stdout.write(f"{left1} {ways1}\n")

    best2 = 10 ** 9
    ways2 = 0
    for r in range(1, N - 1):
        for c in range(1, N - 1):
            if blocked[r][c]:
                continue
            blocked[r][c] = True
            total_fruit -= 1
            bl = 10 ** 9
            for sr in range(1, N - 1):
                if bl <= 0:
                    break
                for sc in range(1, N - 1):
                    if blocked[sr][sc]:
                        continue
                    memo.clear()
                    body = 1 << id_of(sr, sc)
                    left = total_fruit - dfs(sr, sc, body, 1)
                    if left < bl:
                        bl = left
                    if bl <= 0:
                        break
            total_fruit += 1
            blocked[r][c] = False
            if bl >= left1:
                continue
            if bl < best2:
                best2 = bl
                ways2 = 1
            elif bl == best2:
                ways2 += 1

    if best2 == 10 ** 9:
        sys.stdout.write("-1\n")
    else:
        sys.stdout.write(f"{best2} {ways2}\n")


main()
