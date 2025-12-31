import sys


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n = int(data[0])
    g = int(data[1])
    k = int(data[2])

    people = []
    voucher = 0
    pos = 3
    for _ in range(n):
        acc = data[pos].decode()
        sc = int(data[pos + 1])
        pos += 2
        if sc >= g:
            voucher += 50
        elif sc >= 60:
            voucher += 20
        people.append((-sc, acc))

    people.sort()
    out = [str(voucher)]
    rank = 0
    prev = None
    for i, (negsc, acc) in enumerate(people):
        if i == 0 or negsc != prev:
            rank = i + 1
            prev = negsc
        if rank > k:
            break
        out.append("%d %s %d" % (rank, acc, -negsc))
    sys.stdout.write("\n".join(out) + "\n")


main()
