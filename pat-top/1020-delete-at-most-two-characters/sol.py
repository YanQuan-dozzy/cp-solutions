import sys


def main():
    s = sys.stdin.buffer.read().split()[0].decode()
    n = len(s)

    E0 = [0] * (n + 1)
    E1 = [0] * (n + 1)
    E2 = [0] * (n + 1)
    E0[0] = 1
    last = [0] * 26

    for i in range(1, n + 1):
        c = ord(s[i - 1]) - ord('a')
        E0[i] = 1
        v1 = E1[i - 1] + E0[i - 1]
        if last[c] and last[c] == i - 1:
            v1 -= 1
        E1[i] = v1
        if i >= 2:
            v2 = E2[i - 1] + E1[i - 1]
            if last[c]:
                p = last[c]
                k = p - i + 2
                if k == 0:
                    v2 -= E0[p - 1]
                elif k == 1:
                    v2 -= E1[p - 1]
                elif k == 2:
                    v2 -= E2[p - 1]
            E2[i] = v2
        last[c] = i

    sys.stdout.write(f"{1 + E1[n] + E2[n]}\n")


main()
