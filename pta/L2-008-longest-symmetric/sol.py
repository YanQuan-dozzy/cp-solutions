import sys


def main():
    line = sys.stdin.buffer.readline()
    if not line:
        return
    s = line.decode("utf-8")
    while s and s[-1] in "\r\n":
        s = s[:-1]

    n = len(s)
    ans = 0
    for c in range(n):
        l, r = c, c
        while l >= 0 and r < n and s[l] == s[r]:
            if r - l + 1 > ans:
                ans = r - l + 1
            l -= 1
            r += 1
        l, r = c, c + 1
        while l >= 0 and r < n and s[l] == s[r]:
            if r - l + 1 > ans:
                ans = r - l + 1
            l -= 1
            r += 1
    sys.stdout.write("%d\n" % ans)


main()
