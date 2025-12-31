import sys


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    p = 0
    n = int(data[p]); p += 1
    seat = [None] * (n + 1)
    for _ in range(n):
        sid = data[p].decode(); p += 1
        test = int(data[p]); p += 1
        exam = int(data[p]); p += 1
        seat[test] = (sid, exam)
    m = int(data[p]); p += 1
    out = []
    for _ in range(m):
        t = int(data[p]); p += 1
        sid, exam = seat[t]
        out.append("%s %d\n" % (sid, exam))
    sys.stdout.write("".join(out))


main()
