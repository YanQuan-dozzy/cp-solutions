# 蓝桥杯 2025 国赛 Python C 组 · A · 最大周长（结果填空）
# 面积固定为 2025，长、宽均为正整数 a*b=2025，周长 = 2(a+b)。
# 乘积固定时两数越悬殊和越大，故 a=1、b=2025 时周长最大；
# 这里枚举全部因子对取最大值作为第二条独立路径互证。
# 答案：4052。


def main() -> None:
    area = 2025
    best = 0
    for a in range(1, area + 1):
        if area % a == 0:
            b = area // a
            best = max(best, 2 * (a + b))
    print(best)


if __name__ == "__main__":
    main()
