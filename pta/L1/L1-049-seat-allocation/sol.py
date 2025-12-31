import sys

def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n = int(data[0])
    teams = [int(x) for x in data[1:1 + n]]
    max_teams = max(teams)

    ans = [[] for _ in range(n)]
    seat = 0
    last_school = -1
    for team in range(max_teams):
        for _ in range(10):
            for school in range(n):
                if teams[school] <= team:
                    continue
                if last_school == school:
                    seat += 2
                else:
                    seat += 1
                ans[school].append(seat)
                last_school = school

    out = []
    for i in range(n):
        out.append("#%d" % (i + 1))
        row = ans[i]
        for s in range(0, len(row), 10):
            out.append(" ".join(str(v) for v in row[s:s + 10]))
    sys.stdout.write("\n".join(out) + "\n")

main()
