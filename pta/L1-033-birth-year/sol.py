import sys

def kind(y):
    s = "%04d" % y
    num = [0] * 10
    for ch in s:
        num[ord(ch) - 48] += 1
    ds = [num[ord(ch) - 48] for ch in s]
    if any(v == 4 for v in ds):
        return 1
    if any(v == 3 for v in ds):
        return 2
    if all(v == 1 for v in ds):
        return 4
    if any(v == 1 for v in ds):
        return 3
    return 2

def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    m = int(data[0]); n = int(data[1])
    i = 0
    while kind(m + i) != n:
        i += 1
    sys.stdout.write("%d %04d" % (i, m + i))

main()
