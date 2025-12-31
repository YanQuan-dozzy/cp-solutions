# 蓝桥杯 2025 国赛 Python A 组 · D · 倒排索引
# 算法：对每个文档与查询生成 [min, max] 各长度的滑动窗口子串集合，
# 查询集合与某文档集合有交集即匹配成功；复杂度 O(n·|s|·max)，规模内可过。
import sys


def ngrams(word: str, lo: int, hi: int) -> set:
    res = set()
    # 文档长度小于 min 时，索引序列只包含文档本身
    if len(word) < lo:
        res.add(word)
        return res
    for length in range(lo, hi + 1):
        for i in range(len(word) - length + 1):
            res.add(word[i:i + length])
    return res


def main() -> None:
    data = sys.stdin.buffer.read().split()
    n, lo, hi = int(data[0]), int(data[1]), int(data[2])
    docs = data[3:3 + n]
    query = data[3 + n]
    q_set = ngrams(query, lo, hi)
    cnt = 0
    for d in docs:
        if ngrams(d, lo, hi) & q_set:
            cnt += 1
    print(cnt)


if __name__ == "__main__":
    main()
