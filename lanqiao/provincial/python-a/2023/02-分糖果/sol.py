# 蓝桥杯 2023 省赛 Python A 组 · B · 分糖果
# 算法：排序后分三种情况：全相同→平均分；前 x 个相同→尾部若全同则平均分、否则整段塞给一个人；
#       前 x 个不全同→答案是第 x 小的那个字符（其余糖果都塞给首字符更小的人）；复杂度 O(n log n)
import sys


def main():
    data = sys.stdin.buffer.read().split()
    n, x = int(data[0]), int(data[1])
    s = sorted(data[2].decode())

    if s[0] == s[-1]:                    # 只有一种字符，平均分
        ans = s[0] * (-(-n // x))
    elif s[0] == s[x - 1]:               # 前 x 个相同，每人先分一个
        if s[x] == s[-1]:                # 剩下的全是一种字符，平均塞给 x 个人
            ans = s[0] + s[x] * (-(-(n - x) // x))
        else:                            # 否则整段塞给其中一个人最优
            ans = "".join(s[x - 1:])
    else:                                # 前 x 个不全相同，最大串只能是第 x 小的那个字符
        ans = s[x - 1]

    sys.stdout.write(ans + "\n")


if __name__ == "__main__":
    main()
