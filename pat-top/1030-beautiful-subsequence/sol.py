import sys

MOD = 10 ** 9 + 7


def main():
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    m = int(data[1])
    a = [int(x) for x in data[2:2 + n]]
    maxv = max(a) if a else 1

    # 树状数组：值域前缀和
    tree = [0] * (maxv + 1)

    def add(i, v):
        while i <= maxv:
            tree[i] = (tree[i] + v) % MOD
            i += i & (-i)

    def psum(i):
        r = 0
        i = max(i, 0)
        while i > 0:
            r = (r + tree[i]) % MOD
            i -= i & (-i)
        return r

    def rng(l, rr):
        if l > rr:
            return 0
        l = max(l, 1)
        rr = min(rr, maxv)
        if l > rr:
            return 0
        res = (psum(rr) - psum(l - 1)) % MOD
        return res

    bad = 0
    for x in a:
        cnt = 1
        cnt = (cnt + rng(1, x - m - 1)) % MOD
        cnt = (cnt + rng(x + m + 1, maxv)) % MOD
        add(x, cnt)
        bad = (bad + cnt) % MOD

    all_subs = (pow(2, n, MOD) - 1) % MOD
    sys.stdout.write(f"{(all_subs - bad) % MOD}\n")


main()
