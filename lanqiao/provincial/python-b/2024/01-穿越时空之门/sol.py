# 蓝桥杯 2024 省赛 Python B 组 · A · 穿越时空之门
# 算法：枚举 1..2024，比较二进制数位和与四进制数位和；复杂度 O(2024·log)
def main() -> None:
    cnt = 0
    for v in range(1, 2025):
        s2 = bin(v).count("1")          # 二进制各位之和（只有 0/1）
        s4, t = 0, v
        while t:                        # 四进制各位之和
            s4 += t % 4
            t //= 4
        if s2 == s4:
            cnt += 1
    print(cnt)


if __name__ == "__main__":
    main()
