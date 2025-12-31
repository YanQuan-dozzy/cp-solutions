import sys


def nearest_sum(a, t, N):
    res = [0] * (N + 1)
    if t <= 0:
        return res

    L = len(a)
    pref = [0] * (L + 1)
    for i in range(L):
        pref[i + 1] = pref[i] + a[i]

    l = 0
    split = 0
    for p in range(1, N + 1):
        while split < L and a[split] <= p:
            split += 1
        while l + t < L and abs(a[l + t] - p) < abs(a[l] - p):
            l += 1
        r = l + t
        mid = split
        if mid < l:
            mid = l
        elif mid > r:
            mid = r
        leftCnt = mid - l
        rightCnt = r - mid
        res[p] = (p * leftCnt - (pref[mid] - pref[l])
                  + (pref[r] - pref[mid]) - p * rightCnt)
    return res


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    idx = 0
    T = int(data[idx]); idx += 1
    out = []

    for _ in range(T):
        N = int(data[idx]); M = int(data[idx + 1]); k = int(data[idx + 2]); idx += 3
        S = data[idx].decode(); idx += 1

        one = []
        zero = []
        zeroPref = [0] * (N + 1)
        for i in range(1, N + 1):
            c = S[i - 1]
            if c == '1':
                one.append(i)
            else:
                zero.append(i)
            zeroPref[i] = zeroPref[i - 1] + (1 if c == '0' else 0)

        maxL = N - k + 1
        half = k // 2

        winSum = [0] * (N + 1)
        needQuota = [False] * (N + 1)
        anyQuota = False

        for p in range(1, N + 1):
            base = p - half
            if base < 1:
                base = 1
            elif base > maxL:
                base = maxL

            best = None
            bestZeros = N + 1

            l0 = base - 1 if base > 1 else base
            l1 = base + 1 if base < maxL else base

            for l in range(l0, l1 + 1):
                r = l + k - 1
                if p < l or p > r:
                    continue
                dl = p - l
                dr = r - p
                s = dl * (dl + 1) // 2 + dr * (dr + 1) // 2
                zeros = zeroPref[r] - zeroPref[l - 1]
                if best is None or s < best or (s == best and zeros < bestZeros):
                    best = s
                    bestZeros = zeros

            winSum[p] = best
            if bestZeros > M:
                needQuota[p] = True
                anyQuota = True

        if not anyQuota:
            out.append(" ".join(str(winSum[p]) for p in range(1, N + 1)))
            continue

        needOne = k - M
        useZero = [0] * (N + 1)
        useOne = [0] * (N + 1)
        if M > 0 and M <= len(zero):
            useZero = nearest_sum(zero, M, N)
        if needOne > 0 and needOne <= len(one):
            useOne = nearest_sum(one, needOne, N)

        row = []
        for p in range(1, N + 1):
            ans = useZero[p] + useOne[p] if needQuota[p] else winSum[p]
            row.append(str(ans))
        out.append(" ".join(row))

    sys.stdout.write("\n".join(out) + "\n")


main()
