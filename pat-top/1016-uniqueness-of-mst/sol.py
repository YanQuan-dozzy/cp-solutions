import sys


def main():
    data = sys.stdin.buffer.read().split()
    idx = 0
    n = int(data[idx]); idx += 1
    m = int(data[idx]); idx += 1
    es = []
    for _ in range(m):
        u = int(data[idx]); idx += 1
        v = int(data[idx]); idx += 1
        w = int(data[idx]); idx += 1
        es.append((w, u, v))
    es.sort()

    parent = list(range(n + 1))

    def find(arr, x):
        while arr[x] != x:
            arr[x] = arr[arr[x]]
            x = arr[x]
        return x

    total = 0
    used = 0
    unique = True

    i = 0
    while i < m:
        j = i
        while j < m and es[j][0] == es[i][0]:
            j += 1
        # 组内临时并查集
        tmp = list(range(n + 1))
        for k in range(i, j):
            w, u, v = es[k]
            a = find(parent, u)
            b = find(parent, v)
            if a == b:
                continue
            ra = find(tmp, a)
            rb = find(tmp, b)
            if ra == rb:
                unique = False
            else:
                tmp[ra] = rb
        for k in range(i, j):
            w, u, v = es[k]
            a = find(parent, u)
            b = find(parent, v)
            if a != b:
                parent[a] = b
                total += w
                used += 1
        i = j

    if used != n - 1:
        comps = sum(1 for x in range(1, n + 1) if find(parent, x) == x)
        sys.stdout.write(f"No MST\n{comps}\n")
        return
    sys.stdout.write(f"{total}\n{'Yes' if unique else 'No'}\n")


main()
