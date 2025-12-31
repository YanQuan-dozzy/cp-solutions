import sys


def main():
    s = sys.stdin.buffer.read().strip()
    cnt = [0] * 10
    for b in s:
        if 48 <= b <= 57:
            cnt[b - 48] += 1
    out = []
    for d in range(10):
        if cnt[d]:
            out.append("%d:%d\n" % (d, cnt[d]))
    sys.stdout.write("".join(out))


main()
