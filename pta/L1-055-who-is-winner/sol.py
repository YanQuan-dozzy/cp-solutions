import sys


def main():
    tok = sys.stdin.buffer.read().split()
    if len(tok) < 5:
        return
    pa = int(tok[0])
    pb = int(tok[1])
    cnt = int(tok[2]) + int(tok[3]) + int(tok[4])   # 投给 b 的评委票数

    if pa > pb and cnt != 3:
        sys.stdout.write("The winner is a: %d + %d" % (pa, 3 - cnt))
    else:
        sys.stdout.write("The winner is b: %d + %d" % (pb, cnt))


main()
