import sys


def main():
    data = sys.stdin.buffer.read().split()
    if len(data) < 2:
        return
    a, b = int(data[0]), int(data[1])

    parts = []
    count = 0
    total = 0
    for i in range(a, b + 1):
        count += 1
        parts.append("%5d" % i)
        total += i
        if count % 5 == 0 and i != b:
            parts.append("\n")
    parts.append("\nSum = %d" % total)
    sys.stdout.write("".join(parts))


main()
