import math
import sys

CH = "zyxwvutsrqponmlkjihgfedcba"

def main():
    data = sys.stdin.buffer.read().split()
    l = int(data[0]); n = int(data[1])
    n = n - 1
    out = []
    for i in range(l):
        p = math.pow(26, l - i - 1)
        a = int(n / p)
        out.append(CH[a])
        n = int(n - a * p)
    sys.stdout.write("".join(out))

main()
