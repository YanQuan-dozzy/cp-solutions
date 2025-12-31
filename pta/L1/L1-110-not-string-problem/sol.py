import sys


def main():
    data = sys.stdin.buffer.read().split()
    if len(data) < 2:
        return
    p = 0
    N = int(data[p]); p += 1
    M = int(data[p]); p += 1

    cur = [int(v) for v in data[p:p + N]]
    p += N

    for _ in range(M):
        typ = int(data[p]); p += 1
        if typ == 1:
            L1 = int(data[p]); p += 1
            pat = bytes(int(v) for v in data[p:p + L1])
            p += L1
            L2 = int(data[p]); p += 1
            rep = [int(v) for v in data[p:p + L2]]
            p += L2

            pos = bytes(cur).find(pat) if L1 else -1
            if pos >= 0:
                cur = cur[:pos] + rep + cur[pos + L1:]
        elif typ == 2:
            nxt = []
            n = len(cur)
            for i in range(n):
                a = cur[i]
                nxt.append(a)
                if i + 1 < n:
                    b = cur[i + 1]
                    if (a + b) % 2 == 0:
                        nxt.append((a + b) // 2)
            cur = nxt
        else:
            l = int(data[p]); r = int(data[p + 1]); p += 2
            cur[l - 1:r] = cur[l - 1:r][::-1]

    sys.stdout.write(" ".join(str(v) for v in cur) + "\n")


main()
