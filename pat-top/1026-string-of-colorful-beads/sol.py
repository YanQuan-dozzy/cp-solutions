import sys


def main():
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    val = [0] * (n + 1)
    for i in range(1, n + 1):
        val[i] = int(data[i])
    a = [int(x) for x in data[n + 1:n + 1 + n]]

    cnt = [0] * (n + 1)
    best_len = 0
    best_val = -1
    best_l = best_r = 0
    total = 0
    r = 0
    for l in range(n):
        while r < n and cnt[a[r]] == 0:
            cnt[a[r]] = 1
            total += val[a[r]]
            r += 1
        length = r - l
        if length > best_len or (length == best_len and total > best_val):
            best_len = length
            best_val = total
            best_l = l
            best_r = r - 1
        cnt[a[l]] = 0
        total -= val[a[l]]
        if r == l:
            r += 1

    sys.stdout.write(f"{best_val} {best_l} {best_r}\n")


main()
