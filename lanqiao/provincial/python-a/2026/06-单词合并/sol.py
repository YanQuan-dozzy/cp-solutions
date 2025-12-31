# 蓝桥杯 2026 省赛 Python A 组 · F · 单词合并
# 算法：一次操作改变长度 1，所以 (s_i, s_j) 合法 ⇔ 长的那个删掉一个字母就是短的那个；
#       对每个单词枚举所有「删一个字母」的结果（去重）查哈希表，得到的数量乘 2（插入方向对称）；复杂度 O(n·L²)
import sys


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n = int(data[0])
    words = data[1:1 + n]          # 直接用 bytes，切片比 str 快
    st = set(words)
    pairs = 0
    for s in words:
        cand = set()
        for i in range(len(s)):
            cand.add(s[:i] + s[i + 1:])
        for t in cand:
            if t in st:
                pairs += 1         # (s, t)：删掉一个字母得到 t
    print(pairs * 2)               # 插入方向与删除方向一一对应


if __name__ == "__main__":
    main()
