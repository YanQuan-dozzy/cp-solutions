# 蓝桥杯 2026 省赛 Python A 组 · D · 可选数
# 算法：X 是全体 A_i 的公倍数 ⇒ v_p(X) 可取的最大值就是 max_i v_p(A_i)。
#       对 K 的每个素因子幂 p^e：若 max_i v_p(A_i) < e，则 P 必须含 p^e；复杂度 O(sqrt(K) + N·ω(K)·log)
import sys


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n, K = int(data[0]), int(data[1])
    a = [int(x) for x in data[2:2 + n]]

    ans = 1
    x = K
    p = 2
    while p * p <= x:
        if x % p == 0:
            e, pe = 0, 1
            while x % p == 0:
                x //= p
                e += 1
                pe *= p
            best = 0
            for v in a:
                if v % p == 0:
                    t = 0
                    while v % p == 0 and t < e:
                        v //= p
                        t += 1
                    if t > best:
                        best = t
                        if best >= e:
                            break
            if best < e:
                ans *= pe
        p += 1 if p == 2 else 2
    if x > 1:                               # K 剩下的那个素因子，指数为 1
        for v in a:
            if v % x == 0:
                break
        else:
            ans *= x
    print(ans)


if __name__ == "__main__":
    main()
