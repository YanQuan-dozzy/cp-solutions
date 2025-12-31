import sys


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    pos = 0
    n = int(data[pos]); pos += 1
    k = int(data[pos]); pos += 1
    m = int(data[pos]); pos += 1

    scores = []
    for _ in range(n):
        s = 0
        mx = 0
        mn = 100
        for _ in range(k):
            x = int(data[pos]); pos += 1
            s += x
            if x > mx:
                mx = x
            if x < mn:
                mn = x
        scores.append((s - mx - mn) * 1.0 / (k - 2))

    scores.sort(reverse=True)
    m = min(m, n)
    scores = scores[:m]
    scores.sort()

    sys.stdout.write(" ".join("%.3f" % x for x in scores) + "\n")


main()
