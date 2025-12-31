import sys


def main():
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    a = [int(x) for x in data[1:1 + n]]

    total = 0
    for i in range(n):
        for j in range(i + 1, n):
            if a[i] > a[j]:
                total += 1

    # inv[i][j] = [i..j] 内部逆序对个数
    inv = [[0] * n for _ in range(n)]
    for j in range(n):
        c = 0
        col = [0] * n
        for i in range(j - 1, -1, -1):
            if a[i] > a[j]:
                c += 1
            col[i] = c
        for i in range(j):
            inv[i][j] = (inv[i][j - 1] if i + 1 <= j - 1 else 0) + col[i]

    out = []
    for i in range(n):
        for j in range(i, n):
            ln = j - i + 1
            inside = inv[i][j]
            ans = total - inside + (ln * (ln - 1) // 2 - inside)
            out.append(str(ans))
    sys.stdout.write(" ".join(out) + "\n")


main()
