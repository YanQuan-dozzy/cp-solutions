import sys

def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    r = int(data[0])
    out = []
    p = 1
    for _ in range(r):
        h = int(data[p]); w = int(data[p + 1]); p += 2
        weight = int((h - 100) * 0.9 * 2)
        d = w - weight
        if d < weight * 0.1 and d > -weight * 0.1:
            out.append("You are wan mei!")
        elif d >= weight * 0.1:
            out.append("You are tai pang le!")
        else:
            out.append("You are tai shou le!")
    sys.stdout.write("\n".join(out) + "\n")

main()
