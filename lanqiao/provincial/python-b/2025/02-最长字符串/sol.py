# 蓝桥杯 2025 省赛 Python B 组 · B · 最长字符串
# 算法：把单词按「字母多重集」分组，从长度 1 的多重集开始逐层扩展（每个多重集可加任意一个字母），
#       记录最深一层中字典序最小的单词；复杂度 O(总长度 * 26 * log L)
import sys


def main():
    data = sys.stdin.buffer.read().split()          # 读入 words.txt 的全部单词
    if not data:
        return

    # groups[key] = 该字母多重集下字典序最小的单词（key 为排序后的字节串）
    groups = {}
    for w in data:
        key = bytes(sorted(w))
        old = groups.get(key)
        if old is None or w < old:
            groups[key] = w

    # 第 1 层：长度为 1 的单词
    cur = {k for k in groups if len(k) == 1}
    if not cur:
        return
    best = min(groups[k] for k in cur)

    while True:                                     # 逐层扩展：已有优美前缀多重集 -> 再加一个字母
        nxt = set()
        for k in cur:
            for c in range(97, 123):
                nk = bytes(sorted(k + bytes((c,))))
                if nk in groups:
                    nxt.add(nk)
        if not nxt:
            break
        cur = nxt
        cand = min(groups[k] for k in cur)          # 同层取字典序最小的单词
        best = cand

    sys.stdout.write(best.decode() + "\n")


if __name__ == "__main__":
    main()
