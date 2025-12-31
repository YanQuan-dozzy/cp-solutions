# 蓝桥杯 2026 省赛 Python B 组 · B · 干涉条纹
# 算法：枚举平方数 S=k^2，按 a 的取值范围分三段等差数列计数后求和；复杂度 O(sqrt(A+B))
import sys


def main() -> None:
    A = 20269876543210      # a 的上界
    B = 20260123456789      # b 的上界
    MOD = 998244353
    total = A + B

    ans = 0
    k = 0
    while k * k <= total:
        s = k * k
        if s <= B:
            # 0 <= a <= s <= B，b = s - a 自动合法
            cnt = s + 1
        elif s <= A:
            # b 可以取满 [0, B]，a = s - b 仍 <= A
            cnt = B + 1
        else:
            # a <= A 且 b <= B，夹在中间
            cnt = total - s + 1
        ans += cnt
        k += 1

    sys.stdout.write(str(ans % MOD) + "\n")


if __name__ == "__main__":
    main()
