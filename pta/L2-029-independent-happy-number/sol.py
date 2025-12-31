import sys

LIM = 10000


def pingfanghe(x):
    if x == LIM:
        return 1
    a1 = x // 1000
    a2 = x // 100 % 10
    a3 = x % 100 // 10
    a4 = x % 10
    return a1 * a1 + a2 * a2 + a3 * a3 + a4 * a4


def sushu(x):
    if x == 1:
        return False
    i = 2
    while i * i <= x:
        if x % i == 0:
            return False
        i += 1
    return True


def main():
    data = sys.stdin.buffer.read().split()
    if len(data) < 2:
        return
    n = int(data[0])
    m = int(data[1])

    cc = [0] * (LIM + 1)
    for i in range(1, LIM + 1):
        cc[i] = pingfanghe(i)

    # used[v]：区间 [n,m] 内有数的各位平方和等于 v，即 v 被别的数依附
    used = bytearray(LIM + 1)
    for i in range(n, m + 1):
        used[cc[i]] = 1

    out = []
    for i in range(n, m + 1):
        if used[i]:
            continue
        # 幸福数判定：沿平方和链走，成环则不是
        a = i
        seen = set()
        cyc = False
        while cc[a] != 1:
            v = cc[a]
            if v in seen:
                cyc = True
                break
            seen.add(v)
            a = v
        if cyc:
            continue

        count = 1
        x = i
        while pingfanghe(x) != 1:
            count += 1
            x = pingfanghe(x)
        if sushu(i):
            count *= 2
        out.append("%d %d" % (i, count))

    if out:
        sys.stdout.write("\n".join(out) + "\n")
    else:
        sys.stdout.write("SAD")


main()
