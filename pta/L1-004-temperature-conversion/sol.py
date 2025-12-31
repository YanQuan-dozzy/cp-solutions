import sys


def trunc_div(a, b):
    """C 的整数除法：向零截断。"""
    q = abs(a) // abs(b)
    return q if (a >= 0) == (b >= 0) else -q


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    f = int(data[0])
    sys.stdout.write("Celsius = %d" % trunc_div(5 * (f - 32), 9))


main()
