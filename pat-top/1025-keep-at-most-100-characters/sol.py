import sys

MOD = 10 ** 9 + 7
LIM = 100


def main():
    s = sys.stdin.buffer.read().split()[0].decode()
    dp = [0] * (LIM + 1)
    dp[0] = 1
    last = [[0] * (LIM + 1) for _ in range(26)]

    for ch in s:
        c = ord(ch) - ord('a')
        ndp = dp[:]
        for k in range(1, LIM + 1):
            v = (dp[k] + dp[k - 1] - last[c][k - 1]) % MOD
            ndp[k] = v
        for k in range(LIM + 1):
            last[c][k] = dp[k]
        dp = ndp

    ans = sum(dp[1:]) % MOD
    sys.stdout.write(f"{ans}\n")


main()
