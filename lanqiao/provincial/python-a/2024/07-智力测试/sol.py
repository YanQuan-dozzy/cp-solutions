# 蓝桥杯 2024 省赛 Python A 组 · G · 智力测试
# 与 2024 省赛研究生组 F 题同题：
# 行列各自按不同值分层，走法 = C(u+v,u) × 中间各层行数之积 × 中间各层列数之积；
# 层数差为 0 时必须已经站在目标行/列上。
import sys
from bisect import bisect_right

MOD = 1000000007


def build(vals, length):
    uniq = sorted(set(vals[1:]))
    lv = [0] * (length + 1)
    cnt = [0] * len(uniq)
    for i in range(1, length + 1):
        p = bisect_right(uniq, vals[i]) - 1
        lv[i] = p
        cnt[p] += 1
    pre = [1] * (len(uniq) + 1)
    for i in range(len(uniq)):
        pre[i + 1] = pre[i] * cnt[i] % MOD
    return lv, pre


def main():
    data = sys.stdin.buffer.read().split()
    it = iter(data)
    n = int(next(it)); m = int(next(it)); T = int(next(it))
    R = [0] + [int(next(it)) for _ in range(n)]
    C = [0] + [int(next(it)) for _ in range(m)]
    lvR, preR = build(R, n)
    lvC, preC = build(C, m)

    L = n + m + 5
    fac = [1] * (L + 1)
    for i in range(1, L + 1):
        fac[i] = fac[i - 1] * i % MOD
    ifac = [1] * (L + 1)
    ifac[L] = pow(fac[L], MOD - 2, MOD)
    for i in range(L, 0, -1):
        ifac[i - 1] = ifac[i] * i % MOD

    out = []
    for _ in range(T):
        sr = int(next(it)); sc = int(next(it)); tr = int(next(it)); tc = int(next(it))
        u = lvR[tr] - lvR[sr]
        v = lvC[tc] - lvC[sc]
        if u < 0 or v < 0 or (u == 0 and sr != tr) or (v == 0 and sc != tc):
            out.append(0)
            continue
        ans = fac[u + v] * ifac[u] % MOD * ifac[v] % MOD
        if u > 0:
            ans = ans * preR[lvR[tr]] % MOD * pow(preR[lvR[sr] + 1], MOD - 2, MOD) % MOD
        if v > 0:
            ans = ans * preC[lvC[tc]] % MOD * pow(preC[lvC[sc] + 1], MOD - 2, MOD) % MOD
        out.append(ans)
    sys.stdout.write("\n".join(map(str, out)) + "\n")


if __name__ == "__main__":
    main()
