import sys


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n = int(data[0])
    cnt = 0
    for i in range(n):
        if i + 1 >= len(data):
            break
        if int(data[i + 1]) < 1700:
            cnt += 1
    sys.stdout.write("%d\n" % cnt)


main()
