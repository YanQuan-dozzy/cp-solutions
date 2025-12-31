import sys


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    pos = 0
    n = int(data[pos]); pos += 1
    m = int(data[pos]); pos += 1
    k = int(data[pos]); pos += 1

    out = []
    for _ in range(k):
        arr = [int(x) for x in data[pos:pos + n]]
        pos += n
        st = []
        nxt = 1
        ok = True
        for v in arr:
            if v == nxt:
                nxt += 1
                while st and st[-1] == nxt:
                    st.pop()
                    nxt += 1
            else:
                if len(st) >= m:
                    ok = False
                    break
                st.append(v)
        out.append("YES" if (ok and nxt == n + 1) else "NO")
    sys.stdout.write("\n".join(out) + "\n")


main()
