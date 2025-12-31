# 蓝桥杯 2023 国赛 Python B 组 · H · 最长回文前后缀
# 算法：Manacher + 前后缀匹配。令 T 为 S 的翻转；拼接出的回文串由「S 与 T 的公共前缀」
# 与「接在该前缀之后的一个回文串」两部分组成。对 S、T 各跑一遍 Manacher，
# 求出以每个扩展位置为左端点的最长回文长度（饱和回文 + 前向刷出的不饱和子回文），
# 再从前向后匹配 S 与 T 的公共前缀，统计答案。复杂度 O(n)，n ≤ 1e5。
import sys


def manacher_longest(st: str):
    """返回扩展串 h 与 l：l[i] 为以扩展位置 i 为左端点的最长回文长度。"""
    h = ["$", "#"]
    for ch in st:
        h.append(ch)
        h.append("#")
    h.append("&")
    size = len(h)
    radius = [0] * size
    longest = [0] * size
    mr = c = 0

    for i in range(1, size - 1):
        if i < mr:
            radius[i] = min(radius[2 * c - i], mr - i)
        else:
            radius[i] = 1
        while h[i + radius[i]] == h[i - radius[i]]:
            radius[i] += 1
        if i + radius[i] - 1 > mr:
            mr = i + radius[i] - 1
            c = i
        left = i - radius[i] + 1
        if radius[i] - 1 > longest[left]:
            longest[left] = radius[i] - 1

    # 前向刷：包含被饱和回文包住的不饱和子回文
    for i in range(3, size - 1, 2):
        if longest[i - 2] - 2 > longest[i]:
            longest[i] = longest[i - 2] - 2
    return h, longest


def main() -> None:
    data = sys.stdin.buffer.read().split()
    s = data[0].decode() if data else ""
    rev = s[::-1]

    h1, l1 = manacher_longest(s)
    h2, l2 = manacher_longest(rev)

    ans = 0
    for i in range(2, len(h1), 2):
        ans = max(ans, (i - 2) + l1[i - 1], (i - 2) + l2[i - 1])
        if h1[i] != h2[i]:
            break
    print(ans)


if __name__ == "__main__":
    main()
