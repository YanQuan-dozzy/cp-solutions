# 蓝桥杯 2025 国赛 Python B 组 · F · 免费披萨
# 合法编号：1..8 排列后再插入一个 1..8，即数字多重集为 {1,2,...,8} 外加一个重复数字。
# 枚举每种重复数字对应的多重集排列（共 9!/2 × 8 = 1,451,520 个），
# 计算 gcd(n, num)：取 gcd 最大者；gcd 并列时取数值最小的编号。
# 枚举量固定，gcd 由 math.gcd 在 C 层完成；规模可接受。
import sys
import math


def main() -> None:
    n = int(sys.stdin.buffer.read().split()[0])
    best_g = -1
    best_num = None

    for dup in range(1, 9):
        digits = list(range(1, 9)) + [dup]
        digits.sort()
        used = [False] * 9
        cur = []

        def rec() -> None:
            nonlocal best_g, best_num
            if len(cur) == 9:
                num = 0
                for d in cur:
                    num = num * 10 + d
                g = math.gcd(num, n)
                if g > best_g or (g == best_g and (best_num is None or num < best_num)):
                    best_g, best_num = g, num
                return
            prev = -1
            for i in range(9):
                if used[i] or digits[i] == prev:
                    continue
                prev = digits[i]
                used[i] = True
                cur.append(digits[i])
                rec()
                cur.pop()
                used[i] = False

        rec()

    print(best_num)


if __name__ == "__main__":
    main()
