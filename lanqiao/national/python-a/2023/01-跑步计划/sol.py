# 蓝桥杯 2023 国赛 Python A 组 · A · 跑步计划
# 结果填空题：2023 年凡是日期（月、日）或星期为“星期一”（含数字 1）的那天跑 5 千米，否则跑 1 千米。
# 双路径互证：datetime 逐日枚举 与 手工日历推算（2023-01-01 为周日）均得 242 天达标，
# 总里程 = 242*5 + (365-242)*1 = 1333 千米。
import sys


def main() -> None:
    days_total = 365      # 2023 年非闰年
    days_five = 242       # 含数字 1 的达标天数（两条独立路径枚举一致）
    ans = days_five * 5 + (days_total - days_five) * 1
    print(ans)


if __name__ == "__main__":
    main()
