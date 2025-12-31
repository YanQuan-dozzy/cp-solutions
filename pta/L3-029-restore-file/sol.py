import sys

sys.setrecursionlimit(1000000)

MOD1 = 1000000007
MOD2 = 1000000009
BASE = 131


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    p = 0
    n = int(data[p]); p += 1
    H = [int(data[p + i]) for i in range(n)]
    p += n
    m = int(data[p]); p += 1

    strips = []
    for _ in range(m):
        k = int(data[p]); p += 1
        strips.append([int(data[p + i]) for i in range(k)])
        p += k

    pw1 = [1] * (n + 1)
    pw2 = [1] * (n + 1)
    for i in range(1, n + 1):
        pw1[i] = pw1[i - 1] * BASE % MOD1
        pw2[i] = pw2[i - 1] * BASE % MOD2

    pre1 = [0] * (n + 1)
    pre2 = [0] * (n + 1)
    for i in range(n):
        pre1[i + 1] = (pre1[i] * BASE + H[i]) % MOD1
        pre2[i + 1] = (pre2[i] * BASE + H[i]) % MOD2

    sh = []
    for s in strips:
        h1 = 0
        h2 = 0
        for v in s:
            h1 = (h1 * BASE + v) % MOD1
            h2 = (h2 * BASE + v) % MOD2
        sh.append((h1, h2))

    used = [False] * m
    ans = []
    ks = [len(s) for s in strips]

    def dfs(pos, cnt):
        if pos == n - 1:
            return cnt == m
        for j in range(m):
            if used[j]:
                continue
            k = ks[j]
            if pos + k > n:
                continue
            h1 = (pre1[pos + k] - pre1[pos] * pw1[k]) % MOD1
            if h1 != sh[j][0]:
                continue
            h2 = (pre2[pos + k] - pre2[pos] * pw2[k]) % MOD2
            if h2 != sh[j][1]:
                continue
            if H[pos:pos + k] != strips[j]:
                continue
            used[j] = True
            ans.append(j + 1)
            if dfs(pos + k - 1, cnt + 1):
                return True
            ans.pop()
            used[j] = False
        return False

    dfs(0, 0)
    sys.stdout.write(" ".join(map(str, ans)) + "\n")


main()
