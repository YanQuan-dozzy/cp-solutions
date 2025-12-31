# 蓝桥杯 2023 省赛 Python A 组 · A · 特殊日期
# 算法：枚举 1900-01-01 ~ 9999-12-31 的每个日期，比较年份数位和与「月数位和 + 日数位和」；复杂度 O(天数) ≈ 3e6
def digit_sum(x):
    s = 0
    while x:
        s += x % 10
        x //= 10
    return s


def main():
    md = [31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31]
    ans = 0
    for y in range(1900, 10000):
        sy = digit_sum(y)
        leap = (y % 400 == 0) or (y % 4 == 0 and y % 100 != 0)
        for m in range(1, 13):
            sm = digit_sum(m)
            dmax = md[m - 1] + (1 if m == 2 and leap else 0)
            for d in range(1, dmax + 1):
                if sy == sm + digit_sum(d):
                    ans += 1
    print(ans)


if __name__ == "__main__":
    main()
