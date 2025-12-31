# 蓝桥杯 2023 省赛 Python A 组 · E · 翻转
# 算法：对 S、T 各做游程编码。翻转一个「长度为 1 的内部 run」会把它并进两侧同色 run，
#       所以 S 的 run 序列要按顺序切成若干段对应 T 的 run：段首段尾同色、段内长度和等于 T 该 run 长度、
#       段内奇数偏移的 run 长度必须恰为 1；答案 = (S 的 run 数 - T 的 run 数) / 2；复杂度 O(|S|+|T|)
# 与 lanqiao/provincial/cpp-c/2023/05-翻转 同题，算法一致
import sys


def rle(s):
    r = []
    for ch in s:
        if r and r[-1][0] == ch:
            r[-1][1] += 1
        else:
            r.append([ch, 1])
    return r


def solve(T, S):
    a, b = rle(T), rle(S)
    na, nb = len(a), len(b)
    if na > nb or (nb - na) % 2:
        return -1
    i = 0
    for k in range(na):
        p = i
        if p >= nb or b[p][0] != a[k][0]:
            return -1
        total = 0
        q = p - 1
        while total < a[k][1]:
            q += 1
            if q >= nb:
                return -1
            if ((q - p) & 1) and b[q][1] != 1:      # 被翻转的 run 长度必须是 1
                return -1
            total += b[q][1]
            if total > a[k][1]:
                return -1
        if ((q - p) & 1) or b[q][0] != a[k][0]:
            return -1
        i = q + 1
    if i != nb:
        return -1
    return (nb - na) // 2


def main():
    data = sys.stdin.buffer.read().split()
    d = int(data[0])
    out = []
    for t in range(d):
        T = data[1 + 2 * t].decode()
        S = data[2 + 2 * t].decode()
        out.append(str(solve(T, S)))
    sys.stdout.write("\n".join(out) + "\n")


if __name__ == "__main__":
    main()
