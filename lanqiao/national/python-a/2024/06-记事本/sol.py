# 蓝桥杯 2024 国赛 Python A 组 · F · 记事本
# 算法：双栈（对顶栈）模拟光标：left 为光标左侧字符，right 为光标右侧字符
# （栈顶方向靠近光标）。插入进 left；dNh 弹 left，dNl 弹 right；
# nh 左移把 left 栈顶挪到 right，nl 右移反向挪。最终拼 left + 反序 right。
# 复杂度 O(总字符数)。
import sys


def main() -> None:
    t = int(sys.stdin.buffer.readline())
    left = []
    right = []  # 反序存储：栈顶是光标右侧第一个字符
    for _ in range(t):
        line = sys.stdin.buffer.readline().decode().rstrip("\r\n")
        if line.startswith("insert"):
            # 取首尾引号之间的文本
            a = line.index('"')
            b = line.rindex('"')
            left.extend(line[a + 1:b])
        elif line[0] == "d":
            n = int(line[1:-1])
            if line[-1] == "h":  # 删除左侧
                del left[-min(n, len(left)):]
            else:  # 删除右侧
                del right[-min(n, len(right)):]
        else:
            n = int(line[:-1])
            if line[-1] == "h":  # 光标左移
                k = min(n, len(left))
                for _ in range(k):
                    right.append(left.pop())
            else:  # 光标右移
                k = min(n, len(right))
                for _ in range(k):
                    left.append(right.pop())
    sys.stdout.write("".join(left) + "".join(reversed(right)))


if __name__ == "__main__":
    main()
