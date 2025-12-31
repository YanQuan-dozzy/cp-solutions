import sys


def main():
    data = sys.stdin.buffer.read().split()
    if len(data) < 3:
        return
    T, S, t = int(data[0]), int(data[1]), int(data[2])
    if T >= 35 and t >= 33:
        head = "Bu Tie" if S == 1 else "Shi Nei"
        sys.stdout.write("%s\n%d\n" % (head, T))
    else:
        head = "Bu Re" if S == 1 else "Shu Shi"
        sys.stdout.write("%s\n%d\n" % (head, t))


main()
