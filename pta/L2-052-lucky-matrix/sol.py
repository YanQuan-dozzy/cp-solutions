import sys


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    L = int(data[0])
    N = int(data[1])

    comps = []

    def gen(idx, remain, cur):
        if idx == N - 1:
            comps.append(tuple(cur + [remain]))
            return
        for x in range(remain + 1):
            cur.append(x)
            gen(idx + 1, remain - x, cur)
            cur.pop()

    gen(0, L, [])

    col = [0] * N
    answer = 0

    def dfs(row):
        nonlocal answer
        if row == N - 1:
            answer += 1
            return
        for rv in comps:
            ok = True
            for j in range(N):
                if col[j] + rv[j] > L:
                    ok = False
                    break
            if not ok:
                continue
            for j in range(N):
                col[j] += rv[j]
            dfs(row + 1)
            for j in range(N):
                col[j] -= rv[j]

    dfs(0)
    sys.stdout.write(str(answer) + "\n")


main()
