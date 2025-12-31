import sys


def main():
    data = sys.stdin.buffer.read().decode("utf-8", "replace")
    data = data.replace("\r\n", "\n").replace("\r", "\n")
    lines = data.split("\n")
    if not lines:
        return
    head = lines[0].split()
    if len(head) < 2:
        return
    ch = head[0]
    n = int(head[1])

    # 逐行整行读入，不足 n 列补空格（行尾空格可能被编辑器吞掉）
    grid = []
    for i in range(n):
        row = lines[1 + i] if 1 + i < len(lines) else ""
        grid.append(row[:n].ljust(n))

    # 中心对称判定必须在旋转前完成
    same = True
    for i in range(n):
        for j in range(n):
            if grid[i][j] != grid[n - 1 - i][n - 1 - j]:
                same = False
                break
        if not same:
            break

    out = []
    if same:
        out.append("bu yong dao le")
    for i in range(n):
        row = grid[n - 1 - i][::-1]
        out.append("".join(ch if c != " " else " " for c in row))
    sys.stdout.write("\n".join(out) + "\n")


main()
