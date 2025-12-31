import sys

MOD = 10 ** 9 + 7


def main():
    data = sys.stdin.buffer.read().split()
    N = int(data[0])
    A = int(data[1])
    B = int(data[2])

    k = 0
    total = 0
    while total < N:
        k += 1
        total += k
    if total != N:
        sys.stdout.write("0\n")
        return

    dp = [0] * (N + 1)
    dp[0] = 1
    reach = 0
    for i in range(1, k + 1):
        for s in range(reach, -1, -1):
            if not dp[s]:
                continue
            dp[s + i] = (dp[s + i] + dp[s]) % MOD
        reach += i

    lo = max(0, N - B)
    hi = min(A, N)
    ans = sum(dp[lo:hi + 1]) % MOD
    sys.stdout.write(f"{ans}\n")


main()
