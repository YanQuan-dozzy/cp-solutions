import sys


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n = int(data[0])
    T = int(data[1])
    c = [0] * (n + 1)
    for i in range(1, n + 1):
        c[i] = int(data[i + 1])

    S = [[], []]             # 两侧作业堆，栈顶在末尾
    sn = 0
    for i in range(n, 0, -1):
        S[sn].append(i)

    ans = []
    while S[0] or S[1]:
        cur = S[sn]
        other = S[sn ^ 1]
        while cur:
            pid = cur.pop()
            if c[pid] > T:
                other.append(pid)       # 太乱：叠到另一边
            else:
                ans.append(pid)         # 合格：批改
        if other:
            T = sum(c[x] for x in other) // len(other)
            sn ^= 1

    sys.stdout.write(" ".join(map(str, ans)) + "\n")


main()
