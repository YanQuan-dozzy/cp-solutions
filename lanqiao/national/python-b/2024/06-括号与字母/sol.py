# 蓝桥杯 2024 国赛 Python B 组 · F · 括号与字母
# 算法：栈解析所有匹配括号对；对每个被询问的字母，用位置列表 + 二分统计每对括号内部出现次数，
# 计数排序后回答「≥x 的对数」= 总数 - 二分下界。复杂度 O(|S| + Q + 26·P log P)。
import sys
from bisect import bisect_right, bisect_left
from collections import defaultdict


def main() -> None:
    raw = sys.stdin.buffer.read().split()
    s = raw[0].decode()
    q = int(raw[1])

    pairs = []
    stack = []
    for i, ch in enumerate(s):
        if ch == "(":
            stack.append(i)
        elif ch == ")":
            pairs.append((stack.pop(), i))

    queries = defaultdict(list)  # 字母 -> [(x, 询问编号)]
    ans = [0] * q
    idx = 2
    for qid in range(q):
        c = raw[idx].decode()
        x = int(raw[idx + 1])
        idx += 2
        queries[c].append((x, qid))

    for c, lst in queries.items():
        pos = [i for i, ch in enumerate(s) if ch == c]
        counts = sorted(
            bisect_right(pos, r - 1) - bisect_right(pos, l) for l, r in pairs
        )
        p = len(counts)
        for x, qid in lst:
            ans[qid] = p - bisect_left(counts, x)

    sys.stdout.write("\n".join(map(str, ans)))


if __name__ == "__main__":
    main()
