# 蓝桥杯 2024 省赛 Python B 组 · B · 数字串个数
# 算法：容斥，长度 n 的串 = 9^n - 2·8^n + 7^n（不含 0 / 同时含 3 和 7）；复杂度 O(log n)
MOD = 10 ** 9 + 7


def main() -> None:
    n = 10000
    # 9^n：每位取 1..9；不含 3 有 8^n 种，不含 7 有 8^n 种，两者都不含 3、7 有 7^n 种
    ans = (pow(9, n, MOD) - 2 * pow(8, n, MOD) + pow(7, n, MOD)) % MOD
    print(ans)


if __name__ == "__main__":
    main()
