import sys


def main():
    tok = sys.stdin.buffer.read().split()
    if len(tok) < 2:
        return
    x = int(tok[0])
    y = int(tok[1])
    s = (100 * 100 - 100 * y - 100 * (100 - x)) // 2
    sys.stdout.write(str(s))


main()
