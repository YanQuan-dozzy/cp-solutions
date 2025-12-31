# 蓝桥杯 2026 省赛 Python B 组 · A · 和平干饭日
# 算法：逐天递推「1..i 拼接数」对 26 的余数，统计余数为 0 的天数；复杂度 O(2026)
import sys


def main() -> None:
    MOD = 26
    cur = 0          # 1..i 拼接后 mod 26
    ans = 0
    for i in range(1, 2027):
        d = len(str(i))          # 本次拼接要左移的十进制位数
        cur = (cur * pow(10, d, MOD) + i) % MOD
        if cur == 0:
            ans += 1
    sys.stdout.write(str(ans) + "\n")


if __name__ == "__main__":
    main()
