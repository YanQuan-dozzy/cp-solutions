import sys


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    pos = 0
    n = int(data[pos]); pos += 1
    m = int(data[pos]); pos += 1

    graph = [None] * n
    for i in range(n):
        k = int(data[pos]); pos += 1
        graph[i] = [int(x) - 1 for x in data[pos:pos + k]]
        pos += k

    save = [0] * 101
    cur = 0
    out = []
    for _ in range(m):
        op = int(data[pos]); pos += 1
        j = int(data[pos]); pos += 1
        if op == 0:
            cur = graph[cur][j - 1]
        elif op == 1:
            save[j] = cur
            out.append(str(cur + 1))
        else:
            cur = save[j]
    out.append(str(cur + 1))
    sys.stdout.write("\n".join(out) + "\n")


main()
