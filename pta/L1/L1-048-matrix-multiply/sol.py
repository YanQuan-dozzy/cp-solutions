import sys
from operator import mul

def main():
    data = sys.stdin.buffer.read().split()
    p = 0
    ra = int(data[p]); ca = int(data[p + 1]); p += 2
    A = []
    for i in range(ra):
        A.append([int(x) for x in data[p:p + ca]])
        p += ca
    rb = int(data[p]); cb = int(data[p + 1]); p += 2
    B = []
    for i in range(rb):
        B.append([int(x) for x in data[p:p + cb]])
        p += cb

    out = []
    if ca != rb:
        sys.stdout.write("Error: %d != %d\n" % (ca, rb))
        return

    Bt = list(zip(*B)) if cb and rb else [[] for _ in range(cb)]
    lines = ["%d %d" % (ra, cb)]
    for row in A:
        lines.append(" ".join(str(sum(map(mul, row, col))) for col in Bt))
    sys.stdout.write("\n".join(lines) + "\n")

main()
