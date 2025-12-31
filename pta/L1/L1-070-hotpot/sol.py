import sys


def main():
    key = b"chi1 huo3 guo1"
    total = 0
    count = 0
    first = -1

    for line in sys.stdin.buffer.read().splitlines():
        if line == b".":
            break
        total += 1
        if key in line:
            count += 1
            if first == -1:
                first = total

    out = ["%d" % total]
    out.append("-_-#" if count == 0 else "%d %d" % (first, count))
    sys.stdout.write("\n".join(out) + "\n")


if __name__ == "__main__":
    main()
