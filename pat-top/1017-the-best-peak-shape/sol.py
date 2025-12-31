import sys


def main():
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    a = [int(x) for x in data[1:1 + n]]

    sorted_ = sorted(set(a))
    m = len(sorted_)

    def bit_query(tree, i):
        r = 0
        while i > 0:
            if tree[i] > r:
                r = tree[i]
            i -= i & (-i)
        return r

    def bit_update(tree, i, v):
        while i <= m:
            if tree[i] < v:
                tree[i] = v
            i += i & (-i)

    def rank_of(x):
        import bisect
        return bisect.bisect_left(sorted_, x) + 1

    up = [1] * n
    tree = [0] * (m + 1)
    for i in range(n):
        r = rank_of(a[i])
        up[i] = bit_query(tree, r - 1) + 1
        bit_update(tree, r, up[i])

    down = [1] * n
    tree = [0] * (m + 1)
    for i in range(n - 1, -1, -1):
        r = rank_of(a[i])
        down[i] = bit_query(tree, r - 1) + 1
        bit_update(tree, r, down[i])

    best_len = 0
    best_diff = 10 ** 9
    best_idx = -1
    for i in range(n):
        if up[i] < 2 or down[i] < 2:
            continue
        ln = up[i] + down[i] - 1
        diff = abs(up[i] - down[i])
        if ln > best_len or (ln == best_len and diff < best_diff):
            best_len = ln
            best_diff = diff
            best_idx = i

    if best_idx < 0:
        sys.stdout.write("No peak shape\n")
        return
    sys.stdout.write(f"{best_len} {best_idx + 1} {a[best_idx]}\n")


main()
