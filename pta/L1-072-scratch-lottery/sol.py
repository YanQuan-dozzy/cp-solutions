import sys

PRIZE = [
    0, 0, 0, 0, 0, 0,
    10000,      # 6
    36,         # 7
    720,        # 8
    360,        # 9
    80,         # 10
    252,        # 11
    108,        # 12
    72,         # 13
    54,         # 14
    180,        # 15
    72,         # 16
    180,        # 17
    119,        # 18
    36,         # 19
    306,        # 20
    1080,       # 21
    144,        # 22
    1800,       # 23
    3600,       # 24
]


def main():
    data = sys.stdin.buffer.read().split()
    a = [[int(data[i * 3 + j]) for j in range(3)] for i in range(3)]
    missing = 45 - sum(sum(row) for row in a)
    for i in range(3):
        for j in range(3):
            if a[i][j] == 0:
                a[i][j] = missing

    out = []
    p = 9
    for _ in range(3):
        x, y = int(data[p]), int(data[p + 1])
        p += 2
        out.append(str(a[x - 1][y - 1]))

    direction = int(data[p])
    if 1 <= direction <= 3:
        line_sum = sum(a[direction - 1])
    elif 4 <= direction <= 6:
        c = direction - 4
        line_sum = a[0][c] + a[1][c] + a[2][c]
    elif direction == 7:
        line_sum = a[0][0] + a[1][1] + a[2][2]
    else:
        line_sum = a[0][2] + a[1][1] + a[2][0]

    out.append(str(PRIZE[line_sum]) if line_sum < len(PRIZE) else "")
    sys.stdout.write("\n".join(out) + "\n")


if __name__ == "__main__":
    main()
