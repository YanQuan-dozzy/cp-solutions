import sys

MOD = 10 ** 9 + 7


def main():
    s = sys.stdin.buffer.read().split()[0].decode()
    n = len(s)

    G = [0] * n
    G[n - 1] = 1
    for i in range(n - 2, -1, -1):
        G[i] = (1 + 10 * G[i + 1]) % MOD

    ans = 0
    cnt = 0
    for i in range(n):
        if s[i] != '0':
            cnt += 1
        ans = (ans + int(s[i]) * cnt % MOD * G[i]) % MOD
    sys.stdout.write(f"{ans}\n")


main()
