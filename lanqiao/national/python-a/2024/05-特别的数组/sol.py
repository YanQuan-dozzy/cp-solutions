# 蓝桥杯 2024 国赛 Python A 组 · E · 特别的数组
# 算法：删除连续一段后，剩下的是一个前缀 + 一个后缀，且两部分合起来元素互不相同。
# 先求出内部无重复的最长后缀起点 r；再枚举前缀右端点 i，维护后缀起点 r：
# 若前缀值在后缀中出现，就把 r 挪到该值最后一次出现位置之后。答案取
# max(前缀长 + 后缀长)。复杂度 O(n)。
import sys


def main() -> None:
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    a = list(map(int, data[1:1 + n]))

    last = {}
    for i, v in enumerate(a):
        last[v] = i

    # r：内部元素互不相同的最长后缀 [r, n) 的起点
    r = n
    seen = set()
    for i in range(n - 1, -1, -1):
        if a[i] in seen:
            r = i + 1
            break
        seen.add(a[i])
    else:
        r = 0

    ans = n - r  # 只留后缀
    pref = set()
    for i in range(n):
        if a[i] in pref:  # 前缀自身出现重复，再长也不合法
            break
        pref.add(a[i])
        if last[a[i]] >= r:
            r = last[a[i]] + 1
        if r < i + 1:
            r = i + 1
        ans = max(ans, i + 1 + n - r)

    print(ans)


if __name__ == "__main__":
    main()
