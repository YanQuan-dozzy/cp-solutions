# 蓝桥杯 2023 国赛 Python B 组 · C · 偶串
# 算法：统计 26 个小写字母的出现次数奇偶性。每种字符都出现偶数次输出 YES，否则 NO。
# 复杂度 O(n)，字符串长度 ≤ 1e6；用长度 26 的计数数组，避免字典查找常数。
import sys


def main() -> None:
    data = sys.stdin.buffer.read().split()
    s = data[0].decode() if data else ""
    cnt = [0] * 26
    for ch in s:
        cnt[ord(ch) - 97] += 1
    ok = all(c % 2 == 0 for c in cnt)
    print("YES" if ok else "NO")


if __name__ == "__main__":
    main()
