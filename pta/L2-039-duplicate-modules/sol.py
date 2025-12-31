import sys


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    pos = 0
    n = int(data[pos]); pos += 1
    m = int(data[pos]); pos += 1

    counts = {}
    for _ in range(n):
        seq = tuple(int(x) for x in data[pos:pos + m])
        pos += m
        counts[seq] = counts.get(seq, 0) + 1

    groups = sorted(counts.items(), key=lambda kv: (-kv[1], kv[0]))

    out = [str(len(groups))]
    for seq, cnt in groups:
        out.append(" ".join([str(cnt)] + list(map(str, seq))))
    sys.stdout.write("\n".join(out) + "\n")


main()
