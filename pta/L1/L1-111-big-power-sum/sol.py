import sys


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n = int(data[0])

    for k in range(31, 0, -1):
        s = 0
        found = -1
        m = 1
        while True:
            term = 1
            over = False
            for _ in range(k):
                if term > n // m:
                    over = True
                    break
                term *= m
            if over:
                break
            s += term
            if s == n:
                found = m
                break
            if s > n:
                break
            m += 1
        if found != -1:
            parts = ["%d^%d" % (i, k) for i in range(1, found + 1)]
            sys.stdout.write("+".join(parts) + "\n")
            return

    sys.stdout.write("Impossible for %d.\n" % n)


main()
