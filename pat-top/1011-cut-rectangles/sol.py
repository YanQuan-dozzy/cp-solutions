# 1011 Cut Rectangles
# 同 sol.cpp：枚举 8 种刚体变换 x 一对反向贴合的等长边，判定合并多边形是否为轴对齐矩形。
# k <= 10、N <= 20，暴力枚举足够。
import sys


def cross3(a, b, c):
    return (b[0] - a[0]) * (c[1] - a[1]) - (b[1] - a[1]) * (c[0] - a[0])


def psub(a, b):
    return (a[0] - b[0], a[1] - b[1])


def padd(a, b):
    return (a[0] + b[0], a[1] + b[1])


def dotp(a, b):
    return a[0] * b[0] + a[1] * b[1]


def area2(p):
    s = 0
    n = len(p)
    for i in range(n):
        j = (i + 1) % n
        s += p[i][0] * p[j][1] - p[j][0] * p[i][1]
    return s


def make_ccw(p):
    if area2(p) < 0:
        p.reverse()
    return p


def convex_ccw(p):
    n = len(p)
    if n < 3:
        return False
    for i in range(n):
        if cross3(p[(i + n - 1) % n], p[i], p[(i + 1) % n]) <= 0:
            return False
    return True


def simplify(inp):
    q = []
    for v in inp:
        if q and q[-1] == v:
            continue
        q.append(v)
    while len(q) > 1 and q[0] == q[-1]:
        q.pop()

    while True:
        m = len(q)
        if m < 3:
            break
        changed = False
        r = []
        for i in range(m):
            a, b, c = q[(i + m - 1) % m], q[i], q[(i + 1) % m]
            if cross3(a, b, c) == 0:
                if dotp(psub(b, a), psub(c, b)) < 0:
                    return None            # 反向刺 -> 非法
                changed = True
            else:
                r.append(b)
        q = r
        if not changed:
            break
    if len(q) < 3:
        return None
    return q


def is_rect(mg, need):
    p = simplify(mg)
    if p is None or len(p) != 4:
        return False
    for i in range(4):
        a, b, c = p[(i + 3) % 4], p[i], p[(i + 1) % 4]
        if cross3(a, b, c) <= 0:
            return False
        u, v = psub(b, a), psub(c, b)
        if dotp(u, v) != 0:
            return False
        if u[0] != 0 and u[1] != 0:
            return False
    return area2(p) == need


def apply_t(t, v):
    x, y = v
    if t == 0:
        return (x, y)
    if t == 1:
        return (-y, x)
    if t == 2:
        return (-x, -y)
    if t == 3:
        return (y, -x)
    if t == 4:
        return (x, -y)
    if t == 5:
        return (-x, y)
    if t == 6:
        return (y, x)
    return (-y, -x)


def main() -> None:
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    pos = 0
    t = int(data[pos]); pos += 1
    out = []
    for _ in range(t):
        kn = int(data[pos]); pos += 1
        p = []
        for _ in range(kn):
            p.append((int(data[pos]), int(data[pos + 1]))); pos += 2
        km = int(data[pos]); pos += 1
        q = []
        for _ in range(km):
            q.append((int(data[pos]), int(data[pos + 1]))); pos += 2

        make_ccw(p)
        make_ccw(q)

        ans = False
        if convex_ccw(p) and convex_ccw(q):
            need = area2(p) + area2(q)
            for tr in range(8):
                if ans:
                    break
                qt = make_ccw([apply_t(tr, v) for v in q])
                for i in range(kn):
                    if ans:
                        break
                    a, b = p[i], p[(i + 1) % kn]
                    ab = psub(b, a)
                    for j in range(km):
                        c, d = qt[j], qt[(j + 1) % km]
                        if psub(c, d) != ab:      # q 的边要反向贴合
                            continue
                        off = psub(a, d)
                        mg = [p[(i + x) % kn] for x in range(1, kn + 1)]
                        mg += [padd(qt[(j + x) % km], off) for x in range(2, km)]
                        if is_rect(mg, need):
                            ans = True
                            break
        out.append("YES\n" if ans else "NO\n")
    sys.stdout.write("".join(out))


main()
