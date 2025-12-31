# 蓝桥杯 2025 国赛 Python C 组 · E · 倒排索引
# 按 [min,max] 各长度滑动窗口生成 N-Gram 集合；文档短于 min 时索引只含文档本身。
# 查询词的 gram 集合与某文档 gram 集合有交集即匹配成功，统计匹配文档数。
# 复杂度 O(n·L²)，L≤20，n≤1000。
import sys


def grams(s: str, lo: int, hi: int) -> set:
    res = set()
    if len(s) < lo:
        res.add(s)
        return res
    for length in range(lo, min(hi, len(s)) + 1):
        for i in range(0, len(s) - length + 1):
            res.add(s[i:i + length])
    return res


def main() -> None:
    data = sys.stdin.buffer.read().split()
    n, lo, hi = int(data[0]), int(data[1]), int(data[2])
    docs = [grams(x.decode(), lo, hi) for x in data[3:3 + n]]
    q = grams(data[3 + n].decode(), lo, hi)
    ans = sum(1 for d in docs if d & q)
    print(ans)


if __name__ == "__main__":
    main()
