import sys


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n = int(data[0])
    out = []
    pos = 1
    for _ in range(n):
        gender = int(data[pos])
        height = int(data[pos + 1])
        weight = int(data[pos + 2])
        pos += 3
        if gender == 1:
            h_std, w_std = 130, 27
        else:
            h_std, w_std = 129, 25
        if height > h_std:
            first = "ni li hai!"
        elif height == h_std:
            first = "wan mei!"
        else:
            first = "duo chi yu!"
        if weight > w_std:
            second = "shao chi rou!"
        elif weight == w_std:
            second = "wan mei!"
        else:
            second = "duo chi rou!"
        out.append(first + " " + second)
    sys.stdout.write("\n".join(out) + ("\n" if out else ""))


if __name__ == "__main__":
    main()
