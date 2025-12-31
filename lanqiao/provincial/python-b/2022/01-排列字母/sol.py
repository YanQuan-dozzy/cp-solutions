# 蓝桥杯 2022 省赛 Python B 组 · A · 排列字母
# 算法：把字符串按字母序排序后输出；复杂度 O(n log n)
def main():
    s = "WHERETHEREISAWILLTHEREISAWAY"
    print("".join(sorted(s)))


if __name__ == "__main__":
    main()
