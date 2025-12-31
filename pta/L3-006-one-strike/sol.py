import sys

LLMIN = -(1 << 63)
LLMAX = (1 << 63) - 1


def cross(a, b, c):
    return (b[0] - a[0]) * (c[1] - a[1]) - (b[1] - a[1]) * (c[0] - a[0])


def convex(p):
    n = len(p)
    sign = 0
    for i in range(n):
        cr = cross(p[i], p[(i + 1) % n], p[(i + 2) % n])
        if cr == 0:
            return False
        s = 1 if cr > 0 else -1
        if sign == 0:
            sign = s
        elif s != sign:
            return False
    return True


def area2abs(p):
    n = len(p)
    s = 0
    for i in range(n):
        s += p[i][0] * p[(i + 1) % n][1] - p[(i + 1) % n][0] * p[i][1]
    return abs(s)


def tr(p, t):
    x, y = p
    return [((x, y)), ((-y, x)), ((-x, -y)), ((y, -x)),
            ((-x, y)), ((x, -y)), ((y, x)), ((-y, -x))][t]


def solve(A, B):
    if not convex(A) or not convex(B):
        return False
    a2A = area2abs(A)
    a2B = area2abs(B)
    kA, kB = len(A), len(B)

    for i in range(kA):
        uA = A[i]
        vA = A[(i + 1) % kA]
        ex = vA[0] - uA[0]
        ey = vA[1] - uA[1]
        for j in range(kB):
            for t in range(8):
                uB = tr(B[j], t)
                vB = tr(B[(j + 1) % kB], t)
                dx = vB[0] - uB[0]
                dy = vB[1] - uB[1]

                for rev in range(2):
                    if rev == 0:
                        if dx != ex or dy != ey:
                            continue
                        sx, sy = uA[0] - uB[0], uA[1] - uB[1]
                    else:
                        if dx != -ex or dy != -ey:
                            continue
                        sx, sy = uA[0] - vB[0], uA[1] - vB[1]

                    Bt = []
                    xmin = ymin = LLMAX
                    xmax = ymax = LLMIN
                    for q in range(kB):
                        qx, qy = tr(B[q], t)
                        qx += sx
                        qy += sy
                        Bt.append((qx, qy))
                        if qx < xmin: xmin = qx
                        if qx > xmax: xmax = qx
                        if qy < ymin: ymin = qy
                        if qy > ymax: ymax = qy
                    for p in A:
                        if p[0] < xmin: xmin = p[0]
                        if p[0] > xmax: xmax = p[0]
                        if p[1] < ymin: ymin = p[1]
                        if p[1] > ymax: ymax = p[1]

                    maxA = LLMIN; minA = LLMAX
                    for p in A:
                        c = ex * (p[1] - uA[1]) - ey * (p[0] - uA[0])
                        if c > maxA: maxA = c
                        if c < minA: minA = c
                    maxB = LLMIN; minB = LLMAX
                    for p in Bt:
                        c = ex * (p[1] - uA[1]) - ey * (p[0] - uA[0])
                        if c > maxB: maxB = c
                        if c < minB: minB = c
                    if not ((maxA <= 0 and minB >= 0) or (minA >= 0 and maxB <= 0)):
                        continue

                    box2 = 2 * (xmax - xmin) * (ymax - ymin)
                    if a2A + a2B == box2:
                        return True
    return False


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    pos = 0
    n = int(data[pos]); pos += 1
    out = []
    for _ in range(n):
        ka = int(data[pos]); pos += 1
        A = []
        for _ in range(ka):
            A.append((int(data[pos]), int(data[pos + 1])))
            pos += 2
        kb = int(data[pos]); pos += 1
        B = []
        for _ in range(kb):
            B.append((int(data[pos]), int(data[pos + 1])))
            pos += 2
        out.append("YES" if solve(A, B) else "NO")
    sys.stdout.write("\n".join(out) + "\n")


main()
