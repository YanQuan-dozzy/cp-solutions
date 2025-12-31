import sys


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    it = iter(data)
    n = int(next(it))

    sets = []
    for _ in range(n):
        m = int(next(it))
        s = set()
        for _ in range(m):
            s.add(int(next(it)))
        sets.append(sorted(s))

    k = int(next(it))
    out = []
    for _ in range(k):
        x = int(next(it)) - 1
        y = int(next(it)) - 1
        A, B = sets[x], sets[y]
        i = j = 0
        nc = 0
        la, lb = len(A), len(B)
        while i < la and j < lb:
            if A[i] == B[j]:
                nc += 1
                i += 1
                j += 1
            elif A[i] < B[j]:
                i += 1
            else:
                j += 1
        nt = la + lb - nc
        out.append("%.2f%%" % (100.0 * nc / nt))
    sys.stdout.write("\n".join(out) + ("\n" if out else ""))


main()
