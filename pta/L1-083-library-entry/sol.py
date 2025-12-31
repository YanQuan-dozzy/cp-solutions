import sys


def main():
    data = sys.stdin.buffer.read().split()
    a, b, c, d = (int(x) for x in data[:4])

    if c >= a and d >= a:
        out = ["%d-Y %d-Y" % (c, d), "huan ying ru guan"]
    elif c >= a and d < a:
        if c >= b:
            out = ["%d-Y %d-Y" % (c, d), "qing 1 zhao gu hao 2"]
        else:
            out = ["%d-Y %d-N" % (c, d), "1: huan ying ru guan"]
    elif d >= a and c < a:
        if d >= b:
            out = ["%d-Y %d-Y" % (c, d), "qing 2 zhao gu hao 1"]
        else:
            out = ["%d-N %d-Y" % (c, d), "2: huan ying ru guan"]
    else:
        out = ["%d-N %d-N" % (c, d), "zhang da zai lai ba"]

    sys.stdout.write("\n".join(out))


if __name__ == "__main__":
    main()
