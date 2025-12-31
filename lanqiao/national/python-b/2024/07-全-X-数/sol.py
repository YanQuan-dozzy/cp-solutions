# 蓝桥杯 2024 国赛 Python B 组 · G · 全 X 数
# 算法：全 X 数 = d·R_k，R_k=(10^k-1)/9，d∈{1..9}。对每个 d 约去 g=gcd(n,d) 得 mp=n/g；
# 若 gcd(mp,10)≠1 则该 d 无解（R_k 与 10 互素）。否则在模 mp 下递推 R_{k+1}=10R_k+1，
# 找最小 k 使 R_k≡0 mod mp。候选按 (位数 k, 数字 d) 取最小；答案 d·R_k mod 998244353，全无解输出 -1。
import sys
from math import gcd

MOD = 998244353


def minimal_repunit_k(mp: int):
    """最小 k 使 R_k ≡ 0 (mod mp)；不存在返回 None。"""
    if mp == 1:
        return 1
    r = 1 % mp
    seen = set()
    k = 1
    while True:
        if r == 0:
            return k
        if r in seen:
            return None
        seen.add(r)
        r = (r * 10 + 1) % mp
        k += 1


def main() -> None:
    data = sys.stdin.buffer.read().split()
    n = int(data[0])

    best = None  # (k, d)
    for d in range(1, 10):
        mp = n // gcd(n, d)
        if gcd(mp, 10) != 1:
            continue
        k = minimal_repunit_k(mp)
        if k is not None:
            cand = (k, d)
            if best is None or cand < best:
                best = cand

    if best is None:
        print(-1)
        return

    k, d = best
    rep = (pow(10, k, MOD) - 1) * pow(9, MOD - 2, MOD) % MOD
    print(d * rep % MOD)


if __name__ == "__main__":
    main()
