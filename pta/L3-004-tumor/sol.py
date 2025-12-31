import sys


def main():
    head = sys.stdin.buffer.readline().split()
    if len(head) < 4:
        return
    M, N, L, T = map(int, head[:4])

    rest = sys.stdin.buffer.read()
    # 输入只有 0/1，去掉所有空白后逐字节映射成 0/1
    rest = rest.replace(b"\r", b"").replace(b"\n", b"").replace(b" ", b"").replace(b"\t", b"")
    table = bytes(1 if i == 49 else 0 for i in range(256))
    grid = bytearray(rest.translate(table))

    total = M * N * L
    if len(grid) < total:
        grid.extend(b"\x00" * (total - len(grid)))

    MN = M * N
    ans = 0
    for s in range(total):
        if not grid[s]:
            continue
        grid[s] = 0
        stack = [s]
        cnt = 0
        while stack:
            cur = stack.pop()
            cnt += 1
            j = cur % N
            t = cur // N
            i = t % M
            k = t // M
            if j + 1 < N:
                nid = cur + 1
                if grid[nid]:
                    grid[nid] = 0
                    stack.append(nid)
            if j > 0:
                nid = cur - 1
                if grid[nid]:
                    grid[nid] = 0
                    stack.append(nid)
            if i + 1 < M:
                nid = cur + N
                if grid[nid]:
                    grid[nid] = 0
                    stack.append(nid)
            if i > 0:
                nid = cur - N
                if grid[nid]:
                    grid[nid] = 0
                    stack.append(nid)
            if k + 1 < L:
                nid = cur + MN
                if grid[nid]:
                    grid[nid] = 0
                    stack.append(nid)
            if k > 0:
                nid = cur - MN
                if grid[nid]:
                    grid[nid] = 0
                    stack.append(nid)
        if cnt >= T:
            ans += cnt

    sys.stdout.write(str(ans) + "\n")


main()
