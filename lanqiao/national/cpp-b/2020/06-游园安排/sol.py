# 游园安排（1024）
# 切出「大写字母开头 + 若干小写字母」的名字，求字典序严格递增的最长子序列并输出。
# O(n log n) LIS + 前驱回溯。
import sys


def split_names(text):
    """按大写字母切词，返回名字列表。"""
    names, cur = [], ''
    for ch in text:
        if 'A' <= ch <= 'Z' and cur:
            names.append(cur)
            cur = ch
        else:
            cur += ch
    if cur:
        names.append(cur)
    return names


def solve(text):
    names = split_names(text)
    tail = []          # tail[k]：长度 k+1 的上升子序列末尾下标
    pre = [-1] * len(names)
    for i, name in enumerate(names):
        lo, hi = 0, len(tail)
        while lo < hi:                  # 找第一个 >= name 的位置
            mid = (lo + hi) // 2
            if names[tail[mid]] < name:
                lo = mid + 1
            else:
                hi = mid
        if lo:
            pre[i] = tail[lo - 1]
        if lo == len(tail):
            tail.append(i)
        else:
            tail[lo] = i
    seq, i = [], tail[-1]
    while i != -1:
        seq.append(names[i])
        i = pre[i]
    return ''.join(reversed(seq))


def main():
    data = sys.stdin.readline().rstrip('\n')
    print(solve(data))


if __name__ == '__main__':
    main()
