# 折纸打孔（三次折叠）
# 反向展开每个孔（最多 8 个原坐标），用 set 去重，输出数量。O(n log n)。
import sys


def main() -> None:
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    a = int(data[0])
    n = int(data[1])

    pts = set()
    pos = 2
    for _ in range(n):
        s = int(data[pos])
        x = int(data[pos + 1])
        y = int(data[pos + 2])
        pos += 3

        stack = [(s, x, y)]
        while stack:
            st, cx, cy = stack.pop()
            if st == 0:
                pts.add((cx, cy))
            elif st == 1:
                stack.append((0, cx, cy))
                stack.append((0, 4 * a - cx, cy))
            elif st == 2:
                stack.append((1, cx, cy))
                stack.append((1, cx, 2 * a - cy))
            else:
                stack.append((2, cx, cy))
                if cx >= a:
                    stack.append((2, 2 * a - cy, 2 * a - cx))

    sys.stdout.write(str(len(pts)) + "\n")


main()
