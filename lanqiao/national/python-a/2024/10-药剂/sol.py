# 蓝桥杯 2024 国赛 Python A 组 · J · 药剂
# 题意：N 瓶试剂，每步等概率选两瓶合并，新值各 1/2 取 x+y 或 x*y；
# 输出 = 所有合并历史（选瓶序列 × 每步 +/× 选择）末值之和，全程对 mo 取模（mo 不一定是质数）。
# 关键结论：F(S) 必为初等对称多项式 e_1..e_N 的线性组合，F_n = Σ_r c_{n,r} e_r(S)。
# 系数递推：c_{n,r} = (n-1)(n-r) c_{n-1,r} + C(r,2) c_{n-1,r-1}，c_{1,1}=1。
# 复杂度 O(N^2) 时间、O(N) 空间；e_r 用 0/1 背包式对称多项式 DP 求出，再与系数点乘。
import sys


def main() -> None:
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    mo = int(data[1])
    a = [int(x) % mo for x in data[2:2 + n]]

    if n == 1:
        print(a[0] % mo)
        return

    # e[r]：当前已读入数的 r 次初等对称多项式（模 mo）
    e = [0] * (n + 1)
    e[0] = 1
    deg = 0
    for x in a:
        if deg < n:
            deg += 1
        for r in range(deg, 0, -1):
            e[r] = (e[r] + x * e[r - 1]) % mo

    # 系数行：prev[r] = c_{k,r}，从 k=1 递推到 k=n
    prev = [0] * (n + 1)
    prev[1] = 1 % mo
    for k in range(2, n + 1):
        cur = [0] * (n + 1)
        km1 = k - 1
        for r in range(1, k + 1):
            cur[r] = (km1 * (k - r) * prev[r]
                      + (r * (r - 1) // 2) * prev[r - 1]) % mo
        prev = cur

    ans = 0
    for r in range(1, n + 1):
        ans = (ans + prev[r] * e[r]) % mo
    print(ans)


if __name__ == "__main__":
    main()
