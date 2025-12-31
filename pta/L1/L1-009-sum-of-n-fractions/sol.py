import sys
from math import gcd


def trunc_div(a, b):
    """C 语义的整除：向零截断（Python 的 // 是向下取整）。"""
    q = abs(a) // abs(b)
    return -q if (a < 0) != (b < 0) else q


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n = int(data[0])
    num, den = 0, 1
    for tok in data[1:1 + n]:
        a, b = tok.split(b"/")
        a, b = int(a), int(b)
        # 通分求和后立刻约分，避免中间量膨胀
        num = num * b + a * den
        den *= b
        g = gcd(abs(num), den)
        if g:
            num //= g
            den //= g

    q = trunc_div(num, den)
    r = num - q * den
    if num and q == 0:
        out = "%d/%d" % (r, den)
    elif r == 0:
        out = str(q)
    else:
        out = "%d %d/%d" % (q, r, den)
    sys.stdout.write(out + "\n")


main()
