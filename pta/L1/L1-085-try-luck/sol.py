import sys


def main():
    data = sys.stdin.buffer.read().split()
    init = [int(x) for x in data[:6]]
    n = int(data[6])

    out = []
    for i in range(6):
        used = [False] * 7
        used[init[i]] = True

        result = 0
        for _ in range(n):
            for point in range(6, 0, -1):
                if not used[point]:
                    used[point] = True
                    result = point
                    break
        out.append(str(result))

    sys.stdout.write(" ".join(out) + "\n")


if __name__ == "__main__":
    main()
