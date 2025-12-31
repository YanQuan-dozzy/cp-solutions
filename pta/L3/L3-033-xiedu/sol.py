import sys

MOD = 998244353
MAXV = 50
BIG = 1000


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n = int(data[0])
    K = int(data[1])
    a = sorted(int(x) for x in data[2:2 + n])

    Cmb = [[0] * (K + 1) for _ in range(K + 1)]
    for i in range(K + 1):
        Cmb[i][0] = 1
        for j in range(1, i + 1):
            Cmb[i][j] = (Cmb[i - 1][j - 1] + Cmb[i - 1][j]) % MOD
    CmbT = [[0] * (K + 1) for _ in range(K + 1)]
    for c in range(K + 1):
        for num in range(c, K + 1):
            CmbT[c][num] = Cmb[num][c]

    total_max = sum(x - 1 for x in a)
    if K > total_max:
        sys.stdout.write("0\n")
        return

    cur = {0: [0] * (K + 1)}
    cur[0][K] = 1

    ans = 0
    for i in range(n):
        ai = a[i]

        if i == n - 1:
            for mask, wrow in cur.items():
                for b in range(ai, 0, -1):
                    nm = mask | (1 << (b - 1))
                    if nm & (nm + 1):
                        continue
                    c = ai - b
                    if c > K:
                        continue
                    v = wrow[c]
                    if v:
                        ans += v
                        if ans >= MOD:
                            ans -= MOD
            break

        remStart = i + 1
        firstGE = [0] * (MAXV + 2)
        p = n
        for v in range(MAXV, 0, -1):
            while p > remStart and a[p - 1] >= v:
                p -= 1
            firstGE[v] = p

        memo = {0: 0}

        def mincost(mask):
            r = memo.get(mask)
            if r is not None:
                return r
            pc = bin(mask).count('1')
            mx = mask.bit_length()
            if mx - pc > n - remStart:
                memo[mask] = BIG
                return BIG
            cost = 0
            ptr = remStart
            m = mask
            while True:
                lb = (m + 1) & ~m
                v = lb.bit_length()
                if v > MAXV:
                    break
                j = firstGE[v]
                if j < ptr:
                    j = ptr
                if j >= n:
                    break
                cost += a[j] - v
                if cost > K:
                    memo[mask] = BIG
                    return BIG
                m |= lb
                ptr = j + 1
            v = ((m + 1) & ~m).bit_length()
            r = BIG if v <= mx else cost
            memo[mask] = r
            return r

        nxt = {}
        for mask, wrow in cur.items():
            maxNum = -1
            for num in range(K, -1, -1):
                if wrow[num]:
                    maxNum = num
                    break
            if maxNum < 0:
                continue
            if mask & ((1 << ai) - 1):
                reqSelf = mincost(mask)
            else:
                reqSelf = 0

            for b in range(ai, 0, -1):
                c = ai - b
                if c > maxNum:
                    break
                nm = mask | (1 << (b - 1))
                req = reqSelf if nm == mask else mincost(nm)
                need = c + req
                if need > maxNum:
                    continue
                row = nxt.get(nm)
                if row is None:
                    row = [0] * (K + 1)
                    nxt[nm] = row
                ct = CmbT[c]
                for num in range(need, maxNum + 1):
                    w = wrow[num]
                    if w:
                        nn = num - c
                        row[nn] = (row[nn] + w * ct[num]) % MOD
        cur = nxt

    den = pow(n, K, MOD)
    ans = ans % MOD * pow(den, MOD - 2, MOD) % MOD
    sys.stdout.write(str(ans) + "\n")


main()
