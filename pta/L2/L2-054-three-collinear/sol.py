import sys

SHIFT = 1000000
LIM = 1000000


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n = int(data[0])
    p = 1
    sx = [set(), set(), set()]
    for _ in range(n):
        x = int(data[p])
        y = int(data[p + 1])
        p += 2
        sx[y].add(x)

    if not sx[0] or not sx[1] or not sx[2]:
        sys.stdout.write("-1\n")
        return

    xs = [sorted(s) for s in sx]
    c0, c1, c2 = len(xs[0]), len(xs[1]), len(xs[2])

    p01 = c0 * c1
    p12 = c1 * c2
    p02 = c0 * c2
    pairs = min(p01, p12, p02)

    ans = []
    if pairs == p01:
        s2 = sx[2]
        for b in xs[1]:
            t = 2 * b
            for a in xs[0]:
                c = t - a
                if -LIM <= c <= LIM and c in s2:
                    ans.append((b, a, c))
    elif pairs == p12:
        s0 = sx[0]
        for b in xs[1]:
            t = 2 * b
            for c in xs[2]:
                a = t - c
                if -LIM <= a <= LIM and a in s0:
                    ans.append((b, a, c))
    else:
        s1 = sx[1]
        for a in xs[0]:
            for c in xs[2]:
                sm = a + c
                if (sm & 1) == 0:
                    b = sm // 2
                    if -LIM <= b <= LIM and b in s1:
                        ans.append((b, a, c))

    if not ans:
        sys.stdout.write("-1\n")
        return

    ans.sort()   # 按 (b, a) 升序，与题的输出顺序要求一致
    out = ["[%d, 0] [%d, 1] [%d, 2]" % (a, b, c) for b, a, c in ans]
    sys.stdout.write("\n".join(out) + "\n")


main()
