import sys


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n = int(data[0])
    a = [0] * (n + 1)
    for i in range(1, n + 1):
        a[i] = int(data[i])

    b = [0] * (n + 1)
    top = 1

    def dfs(x):
        nonlocal top
        if x <= n:
            dfs(x * 2)
            dfs(x * 2 + 1)
            b[x] = a[top]
            top += 1

    dfs(1)
    sys.stdout.write(" ".join(str(b[i]) for i in range(1, n + 1)))


main()
