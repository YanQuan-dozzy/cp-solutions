import sys

def main():
    data = sys.stdin.buffer.read().split()
    k = int(data[0])
    count = 0
    out = []
    for tok in data[1:]:
        count += 1
        c = tok[0]
        if c == 0x43:      # 'C' ChuiZi -> Bu
            if count > k:
                count = 0
                out.append(tok.decode())
            else:
                out.append("Bu")
        elif c == 0x4A:    # 'J' JianDao -> ChuiZi
            if count > k:
                count = 0
                out.append(tok.decode())
            else:
                out.append("ChuiZi")
        elif c == 0x42:    # 'B' Bu -> JianDao
            if count > k:
                count = 0
                out.append(tok.decode())
            else:
                out.append("JianDao")
        elif c == 0x45:    # 'E' End
            break
    sys.stdout.write("\n".join(out) + ("\n" if out else ""))

main()
