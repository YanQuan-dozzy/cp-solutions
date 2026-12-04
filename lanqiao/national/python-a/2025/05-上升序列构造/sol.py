# 蓝桥杯 2025 国赛 Python A 组 · E · 上升序列构造
# 算法：从左到右贪心。维护上一条已构好的串 prev，处理当前数 cur（字符串形式，相对顺序不变）：
#   - 若按「位数多者大、等长按字典序」比较 prev < cur，无需补零；
#   - 否则需要补零让 cur 刚超过 prev：cnt = len(prev) - len(cur)
#       · prev >= cur（按字符串比较）：在 cur 首位之后插 cnt+1 个 0，答案 += cnt+1；
#       · 否则（等长且存在某一位 cur 更大）：找到第一个 prev[j] < cur[j]，在其后插 cnt 个 0，答案 += cnt。
# 每步都以最少补零把 cur 抬到刚超过 prev，并把结果压到尽量小，给后续留空间。
# 复杂度 O(n·L)，L 为结果串长度。
import sys


def num_less(a: str, b: str) -> bool:
    if len(a) != len(b):
        return len(a) < len(b)
    return a < b


def main() -> None:
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    a = [x.decode() for x in data[1:1 + n]]

    ans = 0
    for i in range(1, n):
        prev = a[i - 1]
        cur = a[i]
        if num_less(prev, cur):
            continue
        cnt = len(prev) - len(cur)
        if prev >= cur:
            cur = cur[0] + "0" * (cnt + 1) + cur[1:]
            ans += cnt + 1
        else:
            for j in range(len(cur)):
                if prev[j] < cur[j]:
                    cur = cur[:j + 1] + "0" * cnt + cur[j + 1:]
                    ans += cnt
                    break
        a[i] = cur

    sys.stdout.write(str(ans) + "\n")


if __name__ == "__main__":
    main()
