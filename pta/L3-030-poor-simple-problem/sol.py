import sys
from array import array


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n = int(data[0])
    p = int(data[1])

    T = int(n ** (2.0 / 3.0))
    if T < 1:
        T = 1
    if T > n:
        T = n
    LIMIT = 22000000
    if T > LIMIT:
        T = LIMIT

    # 线性筛 mu（用 array 压缩内存，n = 10^11 时 T 可达 2.2e7）
    mu = array('b', bytes(T + 1))
    comp = bytearray(T + 1)
    primes = []
    if T >= 1:
        mu[1] = 1
    for i in range(2, T + 1):
        if not comp[i]:
            primes.append(i)
            mu[i] = -1
        for pr in primes:
            v = i * pr
            if v > T:
                break
            comp[v] = 1
            if i % pr == 0:
                mu[v] = 0
                break
            mu[v] = -mu[i]

    pref = array('i', bytes(4 * (T + 1)))
    s = 0
    for i in range(1, T + 1):
        s += mu[i]
        pref[i] = s
    del mu, comp

    # 所有 > T 的查询值都是 n // i 的形式
    bigCnt = n // (T + 1)
    big = [0] * (bigCnt + 1)
    for i in range(bigCnt, 0, -1):
        x = n // i
        res = 1
        l = 2
        while l <= x:
            q = x // l
            r = x // q
            mq = pref[q] if q <= T else big[n // q]
            res -= (r - l + 1) * mq
            l = r + 1
        big[i] = res

    def getM(x):
        if x <= T:
            return pref[x]
        return big[n // x]

    # 数论分块
    qs = []
    prod = []
    cur = 1
    l = 2
    while l <= n:
        q = n // l
        r = n // q
        qs.append(q)
        cur = cur * (n - q) % p
        prod.append(cur)
        l = r + 1

    G = len(qs)
    inv_all = pow(cur, p - 2, p)
    for i in range(G - 1, -1, -1):
        d = n - qs[i]
        prefix = 1 if i == 0 else prod[i - 1]
        inv = inv_all * prefix % p
        inv_all = inv_all * d % p
        prod[i] = inv

    total = 0
    lastM = 1
    for i in range(G):
        q = qs[i]
        r = n // q
        curM = getM(r)
        coeff = (curM - lastM) % p
        lastM = curM
        term = q * prod[i] % p
        term = term * coeff % p
        total = (total + term) % p

    ans = (1 - total) % p
    sys.stdout.write(str(ans) + "\n")


main()
