import sys


def persistence(x):
    steps = 0
    while x >= 10:
        product = 1
        while x > 0:
            product *= x % 10
            x //= 10
        x = product
        steps += 1
    return steps


def main():
    data = sys.stdin.buffer.read().split()
    if len(data) < 2:
        return
    a = int(data[0]); b = int(data[1])

    best = -1
    ans = []
    for x in range(a, b + 1):
        p = persistence(x)
        if p > best:
            best = p
            ans = [x]
        elif p == best:
            ans.append(x)

    out = [str(best), " ".join(str(v) for v in ans)]
    sys.stdout.write("\n".join(out) + "\n")


main()
