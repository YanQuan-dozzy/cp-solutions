import sys


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n = int(data[0])
    odd = even = 0
    for i in range(1, n + 1):
        if int(data[i]) % 2 == 0:
            even += 1
        else:
            odd += 1
    sys.stdout.write("%d %d" % (odd, even))


main()
