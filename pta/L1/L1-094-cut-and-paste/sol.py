import sys


def main():
    data = sys.stdin.buffer.read().split()
    if len(data) < 2:
        return
    s = data[0].decode()
    n = int(data[1])
    p = 2
    for _ in range(n):
        a = int(data[p]); b = int(data[p + 1])
        c = data[p + 2].decode(); d = data[p + 3].decode()
        p += 4
        clip = s[a - 1:b]
        s = s[:a - 1] + s[b:]
        pat = c + d
        i = s.find(pat)
        if i < 0:
            s += clip
        else:
            s = s[:i] + c + clip + d + s[i + len(pat):]
    sys.stdout.write(s + "\n")


main()
