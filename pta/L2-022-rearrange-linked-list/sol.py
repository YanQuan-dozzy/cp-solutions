import sys


def main():
    data = sys.stdin.buffer.read().split()
    if len(data) < 2:
        return
    head = int(data[0])
    n = int(data[1])
    val_of = {}
    nxt = {}
    pos = 2
    for _ in range(n):
        addr = int(data[pos])
        val_of[addr] = int(data[pos + 1])
        nxt[addr] = int(data[pos + 2])
        pos += 3

    order = []
    cur = head
    while cur != -1:
        order.append(cur)
        cur = nxt.get(cur, -1)

    m = len(order)
    reordered = [0] * m
    for i in range(m):
        reordered[i] = order[m - 1 - i // 2] if i % 2 == 0 else order[i // 2]

    out = []
    for i, addr in enumerate(reordered):
        nxt_addr = reordered[i + 1] if i + 1 < m else -1
        if nxt_addr == -1:
            out.append("%05d %d -1" % (addr, val_of[addr]))
        else:
            out.append("%05d %d %05d" % (addr, val_of[addr], nxt_addr))
    if out:
        sys.stdout.write("\n".join(out) + "\n")


main()
