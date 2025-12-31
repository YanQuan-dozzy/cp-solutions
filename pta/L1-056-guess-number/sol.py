import sys


def main():
    tok = sys.stdin.buffer.read().split()
    if not tok:
        return
    n = int(tok[0])
    if n <= 0:
        return

    names = [""] * n
    nums = [0] * n
    total = 0
    p = 1
    for i in range(n):
        names[i] = tok[p].decode("utf-8", "replace")
        nums[i] = int(tok[p + 1])
        total += nums[i]
        p += 2

    # 平均数的一半，正数整除与 C 的截断一致
    target = total // n // 2

    best = abs(nums[0] - target)
    flag = 0
    for i in range(n):
        d = abs(nums[i] - target)
        if d < best:
            best = d
            flag = i

    sys.stdout.write("%d %s" % (target, names[flag]))


main()
