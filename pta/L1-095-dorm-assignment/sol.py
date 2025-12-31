import sys


def main():
    data = sys.stdin.buffer.read().split()
    if len(data) < 3:
        return
    n0, n1, n = int(data[0]), int(data[1]), int(data[2])
    best = -1
    bi = bj = -1
    for i in range(1, n):
        j = n - i
        if n0 % i or n1 % j:
            continue
        a = n0 // i
        b = n1 // j
        if a < 2 or b < 2:
            continue
        diff = abs(a - b)
        if best < 0 or diff < best:
            best = diff
            bi, bj = i, j
    if bi < 0:
        sys.stdout.write("No Solution\n")
    else:
        sys.stdout.write("%d %d\n" % (bi, bj))


main()
