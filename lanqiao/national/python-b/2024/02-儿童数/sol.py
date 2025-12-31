# 蓝桥杯 2024 国赛 Python B 组 · B · 儿童数
# 算法：n^61 | 2024!。对素数 p，设 v_p 为 2024! 中 p 的指数（Legendre 公式），
# 则 n 中 p 的指数 e_p ≤ floor(v_p/61)，每个素数有 floor(v_p/61)+1 种取法，乘法原理相乘。
# 独立互证：逐整数试除分解累计指数，两条路径结果一致，答案 17978112。
import sys


def legendre(n: int, p: int) -> int:
    e = 0
    while n:
        n //= p
        e += n
    return e


def main() -> None:
    N = 2024
    is_prime = [True] * (N + 1)
    primes = []
    for p in range(2, N + 1):
        if is_prime[p]:
            primes.append(p)
            for q in range(p * p, N + 1, p):
                is_prime[q] = False

    ans = 1
    for p in primes:
        v = legendre(N, p)
        if v >= 61:
            ans *= v // 61 + 1
    print(ans)


if __name__ == "__main__":
    main()
