# 蓝桥杯 2025 省赛 Python B 组 · D · 最多次数
# 算法：贪心从左到右扫描，遇到 {l,q,b} 组成的长度 3 窗口就切走并跳过 3 个字符；复杂度 O(|s|)
import sys


def main():
    s = sys.stdin.buffer.read().split()
    if not s:
        return
    s = s[0].decode()
    good = {"lqb", "lbq", "qlb", "qbl", "blq", "bql"}
    n = len(s)
    ans = 0
    i = 0
    while i + 2 < n:
        if s[i:i + 3] in good:
            ans += 1
            i += 3
        else:
            i += 1
    print(ans)


if __name__ == "__main__":
    main()
