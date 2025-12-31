import sys

WEIGHT = [7, 9, 10, 5, 8, 4, 2, 1, 6, 3, 7, 9, 10, 5, 8, 4, 2]
CHECK = "10X98765432"


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n = int(data[0])
    bad = []
    for i in range(1, n + 1):
        s = data[i].decode()
        total = 0
        for j in range(17):
            total += (ord(s[j]) - 48) * WEIGHT[j]
        if CHECK[total % 11] != s[17]:
            bad.append(s)

    if bad:
        sys.stdout.write("".join(x + "\n" for x in bad))
    else:
        sys.stdout.write("All passed")


main()
