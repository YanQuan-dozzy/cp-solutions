import sys


def main():
    sys.setrecursionlimit(1_000_000)
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n = int(data[0])
    A = int(data[1])
    B = int(data[2])

    ans = []

    def dfs(pref, length):
        if length == n:
            if A <= pref <= B:
                ans.append(pref)
            return
        nl = length + 1
        start = 1 if length == 0 else 0     # 首位不能为 0
        base = pref * 10
        for d in range(start, 10):
            np = base + d
            if np % nl == 0:
                dfs(np, nl)

    dfs(0, 0)

    if not ans:
        sys.stdout.write("No Solution\n")
        return
    sys.stdout.write("\n".join(map(str, ans)) + "\n")


main()
