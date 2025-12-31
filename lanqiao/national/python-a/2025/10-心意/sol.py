# 蓝桥杯 2025 国赛 Python A 组 · J · 心意
# 算法：两序列和谐等价于旋转后的 a 与 b 逐元素之差为常数。对循环相邻差序列做 KMP，
# 在 a 差序列的两遍拼接中匹配 b 的差序列，首个匹配起点即最小旋转 k；无解输出 -1。
# 复杂度 O(n)，n ≤ 5×10^5。
import sys


def kmp_first(pat, text):
    n = len(pat)
    if n == 0:
        return 0
    nxt = [0] * n
    j = 0
    for i in range(1, n):
        while j > 0 and pat[i] != pat[j]:
            j = nxt[j - 1]
        if pat[i] == pat[j]:
            j += 1
        nxt[i] = j
    j = 0
    for i, ch in enumerate(text):
        while j > 0 and ch != pat[j]:
            j = nxt[j - 1]
        if ch == pat[j]:
            j += 1
        if j == n:
            return i - n + 1
    return -1


def main() -> None:
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    a = list(map(int, data[1:1 + n]))
    b = list(map(int, data[1 + n:1 + 2 * n]))
    if n == 1:
        print(0)
        return
    # 循环相邻差：ea[i] = a[(i+1) mod n] - a[i]
    ea = [a[(i + 1) % n] - a[i] for i in range(n)]
    eb = [b[(i + 1) % n] - b[i] for i in range(n)]
    start = kmp_first(eb, ea + ea)
    print(start if 0 <= start < n else -1)


if __name__ == "__main__":
    main()
