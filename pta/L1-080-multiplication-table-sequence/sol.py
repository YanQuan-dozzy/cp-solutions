import sys


def main():
    data = sys.stdin.buffer.read().split()
    a1, a2, n = int(data[0]), int(data[1]), int(data[2])

    seq = [a1, a2]
    i = 0
    while len(seq) < n:
        product = seq[i] * seq[i + 1]
        if product < 10:
            seq.append(product)
        else:
            seq.append(product // 10)
            seq.append(product % 10)
        i += 1

    sys.stdout.write(" ".join(str(x) for x in seq[:n]) + "\n")


if __name__ == "__main__":
    main()
