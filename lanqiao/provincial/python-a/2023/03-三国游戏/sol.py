# 蓝桥杯 2023 省赛 Python A 组 · C · 三国游戏
# 算法：对每个国家单独讨论。以魏为例，事件 i 对「X-Y-Z」的贡献为 d_i = A_i-B_i-C_i，
#       选尽量多的事件且总和 > 0：d 降序贪心累加，一旦和 <= 0 就停，此时个数即该国取胜的最多事件数；
#       三国取最大，全为 0 输出 -1；复杂度 O(n log n)
# 与 lanqiao/provincial/cpp-c/2023/03-三国游戏 同题，算法一致
import sys


def best_count(d):
    d.sort(reverse=True)
    s = 0
    cnt = 0
    for v in d:
        s += v
        if s <= 0:
            break
        cnt += 1
    return cnt


def main():
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    A = list(map(int, data[1:1 + n]))
    B = list(map(int, data[1 + n:1 + 2 * n]))
    C = list(map(int, data[1 + 2 * n:1 + 3 * n]))

    best = 0
    # 魏：A - B - C；蜀：B - A - C；吴：C - A - B
    for key in range(3):
        d = []
        for i in range(n):
            if key == 0:
                d.append(A[i] - B[i] - C[i])
            elif key == 1:
                d.append(B[i] - A[i] - C[i])
            else:
                d.append(C[i] - A[i] - B[i])
        best = max(best, best_count(d))

    print(best if best > 0 else -1)


if __name__ == "__main__":
    main()
