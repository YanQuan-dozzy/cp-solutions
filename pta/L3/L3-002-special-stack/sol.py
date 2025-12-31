import sys

MAXV = 100000
TOP = 1
while (TOP << 1) <= MAXV:
    TOP <<= 1


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n = int(data[0])
    pos = 1

    bit = [0] * (MAXV + 2)
    st = []
    out = []

    for _ in range(n):
        op = data[pos]
        pos += 1
        c = op[1]
        if c == 117:                        # 'u' -> Push
            key = int(data[pos])
            pos += 1
            st.append(key)
            i = key
            while i <= MAXV:
                bit[i] += 1
                i += i & -i
        elif c == 111:                      # 'o' -> Pop
            if not st:
                out.append("Invalid")
                continue
            key = st.pop()
            i = key
            while i <= MAXV:
                bit[i] -= 1
                i += i & -i
            out.append(str(key))
        else:                               # PeekMedian
            if not st:
                out.append("Invalid")
                continue
            k = (len(st) + 1) // 2
            idx = 0
            mask = TOP
            while mask:
                nxt = idx + mask
                if nxt <= MAXV and bit[nxt] < k:
                    idx = nxt
                    k -= bit[nxt]
                mask >>= 1
            out.append(str(idx + 1))

    sys.stdout.write("\n".join(out) + ("\n" if out else ""))


main()
