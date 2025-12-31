# 蓝桥杯 2025 国赛 Python A 组 · E · 上升序列构造
# 算法：逐段贪心。维护上一段结果串 P，对当前数 t 插入最少的 0 使结果严格大于 P；
# 长度相等时用记忆化 DP 判断能否构造出大于 P 的最小串，长度更长则首位后统一补 0。
# 每段状态数 O(|t|·|P|)，整体 O(n·L^2)，L 为结果串长度，n ≤ 5000 可过。
import sys

sys.setrecursionlimit(100000)


def build_equal(P: str, t: str, L: int):
    """在长度 L=len(P) 下，把 t 插入若干 0 得到大于 P 的最小串；无解返回 None。"""
    lt = len(t)
    memo = {}

    def feas(i: int, j: int, tight: bool) -> bool:
        # i: 已用 t 下标；j: 已填长度；tight: 前缀是否仍等于 P
        if j == L:
            return (not tight) and i == lt
        if lt - i > L - j:
            return False
        key = (i, j, tight)
        if key in memo:
            return memo[key]
        ok = False
        # 插入 0（首位不能为 0）
        if j != 0 and (not tight or P[j] == '0'):
            if feas(i, j + 1, tight and P[j] == '0'):
                ok = True
        # 取下一个 t 中的数字
        if not ok and i < lt:
            d = t[i]
            if not tight:
                ok = feas(i + 1, j + 1, False)
            elif d > P[j]:
                ok = feas(i + 1, j + 1, False)
            elif d == P[j]:
                ok = feas(i + 1, j + 1, True)
        memo[key] = ok
        return ok

    if not feas(0, 0, True):
        return None

    res = []
    i = j = 0
    tight = True
    while j < L:
        chosen = None
        # 候选 1：插入 0（首位不能为 0）
        if j != 0 and (not tight or P[j] == '0'):
            nt = tight and P[j] == '0'
            if feas(i, j + 1, nt):
                chosen, tight = '0', nt
        # 候选 2：取下一个 t 中的数字
        if chosen is None and i < lt:
            d = t[i]
            if not tight:
                if feas(i + 1, j + 1, False):
                    chosen, i, tight = d, i + 1, False
            elif d > P[j]:
                if feas(i + 1, j + 1, False):
                    chosen, i, tight = d, i + 1, False
            elif d == P[j]:
                if feas(i + 1, j + 1, True):
                    chosen, i, tight = d, i + 1, True
        res.append(chosen)
        j += 1
    return ''.join(res)


def next_pair(P: str, t: str):
    """返回 (新增 0 的个数, 构造出的结果串)。"""
    lp, lt = len(P), len(t)
    # 原串更长，必然大于 P，无需补 0
    if lt > lp:
        return 0, t
    # 先尝试长度与 P 相等的方案
    T = build_equal(P, t, lp)
    if T is not None:
        return lp - lt, T
    # 长度必须达到 lp+1，首位之后统一补 0，得到最长情况下的最小串
    L = lp + 1
    z = L - lt
    return z, t[0] + '0' * z + t[1:]


def main() -> None:
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    nums = [x.decode() for x in data[1:1 + n]]
    prev = nums[0]
    total = 0
    for t in nums[1:]:
        z, prev = next_pair(prev, t)
        total += z
    print(total)


if __name__ == "__main__":
    main()
