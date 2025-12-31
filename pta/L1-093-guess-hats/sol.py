import sys


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    p = 0
    n = int(data[p]); p += 1
    hat = [int(v) for v in data[p:p + n]]
    p += n
    k = int(data[p]); p += 1
    out = []
    for _ in range(k):
        wrong = False
        right = False
        for i in range(n):
            g = int(data[p]); p += 1
            if g == 0:
                continue
            if g == hat[i]:
                right = True
            else:
                wrong = True
        out.append("Da Jiang!!!" if (not wrong and right) else "Ai Ya")
    sys.stdout.write("\n".join(out) + ("\n" if out else ""))


main()
