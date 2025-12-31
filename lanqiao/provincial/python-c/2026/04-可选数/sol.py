# 蓝桥杯 2026 省赛 Python C 组 · D · 可选数
# 算法：可选数就是 L = lcm(A) 的倍数，取 X 为 L 的“最小质因子版本”可知：对 K 的每个质因子 p^e，
#       若 L 中 p 的指数 < e，则 P 必须含满 p^e；否则不需要。答案 = 这些 p^e 之积。复杂度 O(√K + N·ω(K))
import sys


def main() -> None:
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n, k = int(data[0]), int(data[1])
    a = [int(x) for x in data[2:2 + n]]

    ans = 1
    rest = k
    p = 2
    while p * p <= rest:
        if rest % p == 0:
            e = 0
            while rest % p == 0:
                rest //= p
                e += 1
            # L 中 p 的指数 = max_i v_p(A_i)，只需判断是否达到 e
            max_v = 0
            for v in a:
                c = 0
                while c < e and v % p == 0:
                    v //= p
                    c += 1
                if c > max_v:
                    max_v = c
                    if max_v >= e:
                        break
            if max_v < e:
                ans *= p ** e
        p += 1 if p == 2 else 2
    if rest > 1:                       # K 还剩一个大质因子，指数为 1
        max_v = 0
        for v in a:
            if v % rest == 0:
                max_v = 1
                break
        if max_v < 1:
            ans *= rest
    print(ans)


if __name__ == "__main__":
    main()
