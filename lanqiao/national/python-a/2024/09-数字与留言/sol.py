# 蓝桥杯 2024 国赛 Python A 组 · I · 数字与留言
# 统计 1..x 中十进制不含数字 2、4 的正整数，按模 2024 的余数分桶，再数出「三个不同数之和 ≡ y (mod 2024)」
# 的无序三元组个数。
# 1) 数位 DP：f[len][r] = 长度 len 的自由串（允许前导零、只用合法数字）模 2024 为 r 的个数；
#    位数不足 L 的按首位数字累加，位数等于 L 的按 tight 前缀逐位累加。
# 2) 三元组：用有序（可重复）总数 T 做容斥
#       T = Σ_{r+s+t≡y} cnt[r]cnt[s]cnt[t]（用打包成大整数做循环卷积一次算出）
#       V2 = Σ_{r≠s, 2r+s≡y} cnt[r]^2 cnt[s]
#       R3 = Σ_{3r≡y} cnt[r]^3
#    则「三互异」U = (T - 3V2 - R3)/6，「两同一异」V = (V2 - Σ_{r≠s}cnt[r]cnt[s])/2，
#    「三同」W = C(cnt[r0], 3)（3r≡y 在模 2024 下唯一）。答案 = U+V+W。
import sys

MOD = 1000000007
K = 2024
DIGITS = (0, 1, 3, 5, 6, 7, 8, 9)


def main() -> None:
    data = sys.stdin.buffer.read().split()
    if len(data) < 2:
        return
    x = int(data[0])
    y = int(data[1]) % K

    s = str(x)
    L = len(s)

    # p10[i] = 10^i mod K
    p10 = [1] * (L + 1)
    for i in range(1, L + 1):
        p10[i] = p10[i - 1] * 10 % K

    # f[len][r]
    f = [[0] * K for _ in range(L + 1)]
    f[0][0] = 1
    for ln in range(1, L + 1):
        prev = f[ln - 1]
        cur = f[ln]
        for r in range(K):
            c = prev[r]
            if c:
                for d in DIGITS:
                    nr = (r * 10 + d) % K
                    cur[nr] = (cur[nr] + c) % MOD

    cnt = [0] * K
    # 位数不足 L
    for ln in range(1, L):
        row = f[ln - 1]
        mul = p10[ln - 1]
        for d in DIGITS:
            if d == 0:
                continue
            base = d * mul
            for r in range(K):
                c = row[r]
                if c:
                    nr = (base + r) % K
                    cnt[nr] = (cnt[nr] + c) % MOD

    # 位数等于 L：tight 前缀
    pre = 0
    for i in range(L):
        limit = ord(s[i]) - 48
        rest = L - 1 - i
        row = f[rest]
        mul = p10[rest]
        for d in DIGITS:
            if i == 0 and d == 0:
                continue
            if d >= limit:
                break
            base = (pre * 10 + d) % K * mul % K
            for r in range(K):
                c = row[r]
                if c:
                    nr = (base + r) % K
                    cnt[nr] = (cnt[nr] + c) % MOD
        # 继续 tight 要求当前位本身合法
        ok = False
        for d in DIGITS:
            if d == limit:
                ok = True
                break
        if not ok:
            pre = -1
            break
        pre = (pre * 10 + limit) % K
    if pre >= 0:
        cnt[pre] = (cnt[pre] + 1) % MOD        # x 本身

    if not any(cnt):
        print(0)
        return

    # ---- 循环卷积打包成大整数：给出 c2[m] = Σ_{r+s≡m} cnt[r]cnt[s] ----
    W = 128                                     # 每格比特数，保证不进位串扰
    mask = (1 << W) - 1
    packed = 0
    for i in range(K - 1, -1, -1):
        packed = (packed << W) | cnt[i]
    prod = packed * packed
    nbytes = (prod.bit_length() + 7) // 8
    pb = prod.to_bytes(nbytes, "little")
    c2 = [0] * K
    for m in range(2 * K - 1):
        lo = 16 * m
        chunk = int.from_bytes(pb[lo:lo + 16], "little") if lo < nbytes else 0
        if m < K:
            c2[m] = chunk % MOD
        else:
            c2[m - K] = (c2[m - K] + chunk) % MOD

    # T = Σ_r cnt[r] * c2[(y-r) % K]
    T = 0
    for r in range(K):
        c = cnt[r]
        if c:
            T = (T + c * c2[(y - r) % K]) % MOD

    # V2 = Σ_{r≠s, 2r+s≡y} cnt[r]^2 cnt[s]； Q1 = 同上的 cnt[r]cnt[s]
    V2 = 0
    Q1 = 0
    for r in range(K):
        c = cnt[r]
        if c:
            s2 = (y - 2 * r) % K
            if s2 != r:
                V2 = (V2 + c * c % MOD * cnt[s2]) % MOD
                Q1 = (Q1 + c * cnt[s2]) % MOD

    r0 = y * 675 % K                          # 3*675 ≡ 1 (mod 2024)，故 r ≡ 675y
    c0 = cnt[r0]

    inv2 = (MOD + 1) // 2
    inv6 = pow(6, MOD - 2, MOD)

    R3 = c0 * c0 % MOD * c0 % MOD
    U = (T - 3 * V2 - R3) % MOD * inv6 % MOD
    V = (V2 - Q1) % MOD * inv2 % MOD
    Wt = c0 * (c0 - 1) % MOD * (c0 - 2) % MOD * inv6 % MOD
    print((U + V + Wt) % MOD)


if __name__ == "__main__":
    main()
