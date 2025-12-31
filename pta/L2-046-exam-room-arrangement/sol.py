import sys


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n = int(data[0])
    c = int(data[1])

    out = []
    res = 0
    rem = []
    p = 2
    for _ in range(n):
        name = data[p].decode()
        x = int(data[p + 1])
        p += 2
        out.append("%s %d" % (name, (x + c - 1) // c))
        res += x // c
        if x % c:
            rem.append(x % c)

    # 反复取当前最大余数，与 sort 后顺序遍历等价
    rem.sort(reverse=True)

    sc = []      # 每个已开赛场已占用人数，按开赛场的先后（编号）排列
    for t in rem:
        for i in range(len(sc)):
            if t <= c - sc[i]:
                sc[i] += t
                break
        else:
            sc.append(t)
            res += 1

    out.append(str(res))
    sys.stdout.write("\n".join(out))


main()
