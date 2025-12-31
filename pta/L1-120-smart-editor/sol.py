import sys


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    p = 0
    N = int(data[p]); p += 1
    T = data[p].decode(); p += 1

    out = []
    for _ in range(N):
        op = int(data[p]); p += 1

        if op == 1:
            s1 = data[p].decode(); p += 1
            M = len(s1)
            pos = []
            i = T.find(s1)
            while i >= 0 and len(pos) < 3:
                pos.append(i)
                i = T.find(s1, i + 1)
            out.append(" ".join(str(v) for v in pos) if pos else "-1")
        elif op == 2:
            ip = int(data[p]); s2 = data[p + 1].decode(); p += 2
            T = T[:ip] + s2 + T[ip:]
            out.append(T)
        else:
            l = int(data[p]); r = int(data[p + 1]); p += 2
            T = T[:l] + T[l:r + 1][::-1] + T[r + 1:]
            out.append(T)

    sys.stdout.write("\n".join(out) + ("\n" if out else ""))


main()
