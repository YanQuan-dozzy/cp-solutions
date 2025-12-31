import sys


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n = int(data[0])
    nums = [int(x) for x in data[1:1 + n]]
    ops = [x for x in data[1 + n:1 + n + max(0, n - 1)]]

    while ops:
        n1 = nums.pop()
        n2 = nums.pop()
        o = ops.pop()
        if o == b'/' and n1 == 0:
            sys.stdout.write("ERROR: %d/0\n" % n2)
            return
        if o == b'+':
            r = n2 + n1
        elif o == b'-':
            r = n2 - n1
        elif o == b'*':
            r = n2 * n1
        else:
            q = abs(n2) // abs(n1)
            r = q if (n2 < 0) == (n1 < 0) else -q
        nums.append(r)
    sys.stdout.write("%d\n" % nums[0])


main()
