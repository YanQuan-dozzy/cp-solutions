import sys


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n = int(data[0])
    gender = [0] * n
    name = [""] * n
    p = 1
    for i in range(n):
        gender[i] = int(data[p])
        name[i] = data[p + 1].decode()
        p += 2

    out = []
    for i in range(n // 2):
        for j in range(n - 1, 0, -1):
            if gender[i] != gender[j] and gender[j] != 2:
                out.append("%s %s\n" % (name[i], name[j]))
                gender[j] = 2
                break
    sys.stdout.write("".join(out))


main()
