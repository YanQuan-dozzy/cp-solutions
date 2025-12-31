import sys


def main():
    data = sys.stdin.buffer.read().split()
    if len(data) < 3:
        return
    x, y, z = int(data[0]), int(data[1]), int(data[2])

    if x > y:
        x, y = y, x
    if x > z:
        x, z = z, x
    if y > z:
        y, z = z, y
    sys.stdout.write("%d->%d->%d" % (x, y, z))


main()
