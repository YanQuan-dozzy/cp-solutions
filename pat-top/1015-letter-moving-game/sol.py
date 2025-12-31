import sys


def main():
    data = sys.stdin.read().split()
    s, t = data[0], data[1]
    n = len(s)
    best = 0
    for start in range(len(t)):
        pos = 0
        ln = 0
        for i in range(start, len(t)):
            while pos < n and s[pos] != t[i]:
                pos += 1
            if pos == n:
                break
            pos += 1
            ln += 1
        if ln > best:
            best = ln
    sys.stdout.write(f"{n - best}\n")


main()
