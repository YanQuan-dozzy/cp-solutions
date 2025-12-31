# 蓝桥杯 2025 省赛 Python A 组 · B · IPv6
# 算法：长度 = Σ各段长度 + 7 − 最大压缩收益，按「哪些段为零」的 2^8 种模式分类计数；复杂度 O(2^8)
import sys

MOD = 1000000007
G = 8


def save(L, at_start, at_end):
    if at_start and at_end:
        return 2 * L - 3          # 整串全零
    if at_start or at_end:
        return 2 * L - 2          # 贴一端
    return 2 * L - 1              # 内部


def main():
    # 0..65535 的十六进制表示长度之和
    len_sum = 0
    for v in range(1 << 16):
        len_sum += 1 if v == 0 else len(hex(v)) - 2

    p128 = pow(2, 128, MOD)
    p112 = pow(2, 112, MOD)
    total = G * p112 % MOD * (len_sum % MOD) % MOD   # 各组长度之和
    total = (total + 7 * p128) % MOD                 # 7 个冒号

    V = 1 << 16
    sub = 0                                          # 各种零/非零模式下的最大压缩收益之和
    for mask in range(1 << G):
        nz = bin(mask).count("1")                    # 非零段个数
        ways = pow((V - 1) % MOD, nz, MOD)
        best = 0
        g = 0
        while g < G:
            if mask >> g & 1:
                g += 1
                continue
            h = g
            while h + 1 < G and not (mask >> (h + 1) & 1):
                h += 1
            if save(h - g + 1, g == 0, h == G - 1) > best:
                best = save(h - g + 1, g == 0, h == G - 1)
            g = h + 1
        sub = (sub + ways * best) % MOD

    print((total - sub) % MOD)   # 905307083


if __name__ == "__main__":
    main()
