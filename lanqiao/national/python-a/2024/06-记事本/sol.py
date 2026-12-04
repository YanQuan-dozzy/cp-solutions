# 蓝桥杯 2024 国赛 Python A 组 · F · 记事本
# 算法：双栈（对顶栈）模拟光标。left 存光标左侧字符、right 反序存光标右侧字符（栈顶都紧贴光标）：
#   insert：把文本追加到 left；
#   dNh：从 left 顶部删 N 个；dNl：从 right 顶部删 N 个；
#   Nh：把 left 顶部字符挪进 right；Nl：反之。
#   最终输出 left + reverse(right)。
# 注意：删除个数会超过当前一侧长度，也要正确处理 N = 0（切片 [-0:] 会误删全部）。
# 复杂度 O(总字符数)。
import sys


def main() -> None:
    data = sys.stdin.buffer.read().split(b"\n")
    if not data:
        return
    t = int(data[0])
    left = []
    right = []          # 反序存放：末尾元素是光标右侧第一个字符
    for idx in range(1, t + 1):
        if idx < len(data):
            line = data[idx].decode().rstrip("\r")
        else:
            line = ""
        if line.startswith("insert"):
            a = line.index('"')
            b = line.rindex('"')
            left.extend(line[a + 1:b])
        elif line and line[0] == "d":
            n = int(line[1:-1])
            if line[-1] == "h":
                k = len(left) if n > len(left) else n
                if k > 0:
                    del left[len(left) - k:]
            else:
                k = len(right) if n > len(right) else n
                if k > 0:
                    del right[len(right) - k:]
        elif line:
            n = int(line[:-1])
            if line[-1] == "h":
                k = len(left) if n > len(left) else n
                for _ in range(k):
                    right.append(left.pop())
            else:
                k = len(right) if n > len(right) else n
                for _ in range(k):
                    left.append(right.pop())
    sys.stdout.write("".join(left) + "".join(reversed(right)) + "\n")


if __name__ == "__main__":
    main()
