import sys


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    p = 0
    n = int(data[p]); p += 1
    out = []

    for _ in range(n):
        grid = [[0] * 10 for _ in range(10)]
        badval = False
        for i in range(1, 10):
            for j in range(1, 10):
                v = int(data[p]); p += 1
                grid[i][j] = v
                if v < 1 or v > 9:
                    badval = True
        if badval:
            out.append("0")
            continue

        bad = False
        for i in range(1, 10):
            ca = [0] * 10
            cb = [0] * 10
            for j in range(1, 10):
                ca[grid[i][j]] += 1
                cb[grid[j][i]] += 1
            ok = True
            for k in range(1, 10):
                if ca[k] == 0 or cb[k] == 0 or ca[k] > 1 or cb[k] > 1:
                    ok = False
                    break
            if not ok:
                bad = True
                break

        bad_box = False
        for x in (1, 4, 7):
            for y in (1, 4, 7):
                c = [0] * 10
                for i in range(x, x + 3):
                    for j in range(y, y + 3):
                        c[grid[i][j]] += 1
                ok = True
                for k in range(1, 10):
                    if c[k] == 0 or c[k] > 1:
                        ok = False
                        break
                if not ok:
                    bad_box = True
                    break
            if bad_box:
                break

        out.append("0" if (bad or bad_box) else "1")

    sys.stdout.write("\n".join(out) + "\n")


main()
