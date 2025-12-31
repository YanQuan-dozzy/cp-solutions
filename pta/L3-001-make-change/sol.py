import sys


def main():
    data = sys.stdin.buffer.read().split()
    if len(data) < 2:
        return
    n_all = int(data[0])
    m = int(data[1])
    a = sorted(x for x in map(int, data[2:2 + n_all]) if x <= m)
    n = len(a)

    # f[i]：只用 a[i..n-1] 能凑出的金额集合（位掩码，第 j 位表示金额 j）
    full = (1 << (m + 1)) - 1
    f = [0] * (n + 1)
    f[n] = 1
    for i in range(n - 1, -1, -1):
        v = f[i + 1]
        f[i] = (v | (v << a[i])) & full

    if not (f[0] >> m) & 1:
        sys.stdout.write("No Solution\n")
        return

    res = []
    rem = m
    for i in range(n):
        if rem <= 0:
            break
        if a[i] <= rem and (f[i + 1] >> (rem - a[i])) & 1:
            res.append(a[i])
            rem -= a[i]

    sys.stdout.write(" ".join(map(str, res)) + "\n")


main()
