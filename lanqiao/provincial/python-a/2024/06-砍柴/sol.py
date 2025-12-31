# 蓝桥杯 2024 省赛 Python A 组 · F · 砍柴
# 与 2024 省赛研究生组 J 题同题：x 必败 ⇔ 对所有素数 p<=x，x-p 都必胜。
# 反向标记：x 未被标记为必胜即必败，随之把 x+p 全标记为必胜。
# 只算到最大询问值，避免无谓开销（最坏 1e5 时较慢，属可读参考实现）。
import sys


def main():
    data = sys.stdin.buffer.read().split()
    q = [int(x) for x in data[1:]]
    if not q:
        return
    lim = max(q)

    comp = bytearray(lim + 1)
    primes = []
    for i in range(2, lim + 1):
        if not comp[i]:
            primes.append(i)
            for j in range(i * i, lim + 1, i):
                comp[j] = 1

    win = bytearray(lim + 1)
    for x in range(lim + 1):
        if win[x]:
            continue
        for p in primes:
            if x + p > lim:
                break
            win[x + p] = 1

    sys.stdout.write("\n".join("1" if win[x] else "0" for x in q) + "\n")


if __name__ == "__main__":
    main()
