import sys


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n = int(data[0])
    vals = data[1:1 + n]

    A = []   # 当前宝塔
    B = []   # 临时柱
    cnt = 0
    maxh = 0

    for t in vals:
        c = int(t)
        if not A or c < A[-1]:
            A.append(c)
        elif not B or c > B[-1]:
            B.append(c)
        else:
            if len(A) > maxh:
                maxh = len(A)
            A.clear()
            cnt += 1
            while B and B[-1] > c:
                A.append(B.pop())
            A.append(c)

    if A:
        if len(A) > maxh:
            maxh = len(A)
        cnt += 1
        A.clear()
    if B:
        if len(B) > maxh:
            maxh = len(B)
        cnt += 1
        B.clear()

    sys.stdout.write("%d %d" % (cnt, maxh))


main()
