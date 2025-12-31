import sys

def main():
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    out = []
    p = 1
    for _ in range(n):
        name = data[p].decode(); a = int(data[p + 1]); b = int(data[p + 2])
        p += 3
        if not (15 <= a <= 20) or not (50 <= b <= 70):
            out.append(name)
    sys.stdout.write("\n".join(out) + ("\n" if out else ""))

main()
