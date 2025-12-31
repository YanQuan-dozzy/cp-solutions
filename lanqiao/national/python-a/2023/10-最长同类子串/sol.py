# 蓝桥杯 2023 国赛 Python A 组 · J · 最长同类子串
# 同类串定义：两串等长，对任意 i,j，A_i=A_j 当且仅当 B_i=B_j（即结构同构/参数化匹配）。
# 求 S、T 各取一个子串，使二者同类的最大长度 k。
# 本实现枚举两对起点 (i,j)，逐位扩展并用双向映射判定同构，结果正确。
# 复杂度 O(|S|·|T|·k)，只能通过小规模数据；长度 1e5 的满分做法需要参数化后缀
# 数组/哈希等高级结构，本文件未达到满分复杂度（未验证满分）。
import sys


def main() -> None:
    data = sys.stdin.buffer.read().split()
    s = data[0].decode()
    t = data[1].decode()
    m, k = len(s), len(t)
    best = 0

    for i in range(m):
        for j in range(k):
            map_st = {}
            map_ts = {}
            l = 0
            while i + l < m and j + l < k:
                a = s[i + l]
                b = t[j + l]
                if a in map_st and map_st[a] != b:
                    break
                if b in map_ts and map_ts[b] != a:
                    break
                map_st[a] = b
                map_ts[b] = a
                l += 1
            if l > best:
                best = l

    print(best)


if __name__ == "__main__":
    main()
