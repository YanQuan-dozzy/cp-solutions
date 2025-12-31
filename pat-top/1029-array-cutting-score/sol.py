import sys

MOD = 10 ** 9 + 7
PHI = MOD - 1


def pw(b, e):
    b %= MOD
    r = 1
    while e:
        if e & 1:
            r = r * b % MOD
        b = b * b % MOD
        e >>= 1
    return r


def main():
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    m = int(data[1])
    a = [int(x) for x in data[2:2 + n]]
    pre = [0] * (n + 1)
    for i in range(n):
        pre[i + 1] = pre[i] + a[i]

    MX = n + 2
    C = [[0] * (MX + 1) for _ in range(MX + 1)]
    for i in range(MX + 1):
        C[i][0] = 1
        for j in range(1, i + 1):
            C[i][j] = (C[i - 1][j - 1] + C[i - 1][j]) % PHI

    def binom(aa, bb):
        if bb < 0 or aa < 0 or bb > aa:
            return 0
        return C[aa][bb]

    ans = 1
    for i in range(n):
        for j in range(i, n):
            if i == 0 and j == n - 1:
                e = 1 if m == 1 else 0
            elif i == 0:
                e = binom(n - 2 - j, m - 2)
            elif j == n - 1:
                e = binom(i - 1, m - 2)
            else:
                e = binom(i + n - j - 3, m - 3)
            if e == 0:
                continue
            s = (pre[j + 1] - pre[i]) % MOD
            if s == 0:
                sys.stdout.write("0\n")
                return
            ans = ans * pw(s, e) % MOD
    sys.stdout.write(f"{ans}\n")


main()
