# 蓝桥杯 2022 省赛 Python B 组 · G · 全排列的价值
# 算法：价值 = 排列中"递增数对"个数；每个数对在一半排列中递增，答案是 n! * C(n,2) / 2；复杂度 O(n)
import sys

MOD = 998244353


def main():
    n = int(sys.stdin.buffer.read().split()[0])
    fact = 1
    for i in range(2, n + 1):
        fact = fact * i % MOD
    # 答案 = n! * n(n-1) / 4，模意义下乘 4 的逆元
    ans = fact * (n % MOD) % MOD * ((n - 1) % MOD) % MOD * pow(4, MOD - 2, MOD) % MOD
    print(ans)


if __name__ == "__main__":
    main()
