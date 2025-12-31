import sys
from functools import cmp_to_key

MAX_ID = 10000


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    it = iter(data)
    n = int(next(it))

    parent = list(range(MAX_ID))
    present = bytearray(MAX_ID)
    houses = [0] * MAX_ID
    area = [0] * MAX_ID

    def find(x):
        while parent[x] != x:
            parent[x] = parent[parent[x]]
            x = parent[x]
        return x

    def unite(a, b):
        ra, rb = find(a), find(b)
        if ra != rb:
            parent[ra] = rb

    for _ in range(n):
        pid = int(next(it))
        father = int(next(it))
        mother = int(next(it))
        k = int(next(it))
        present[pid] = 1
        if father != -1:
            present[father] = 1
            unite(pid, father)
        if mother != -1:
            present[mother] = 1
            unite(pid, mother)
        for _ in range(k):
            child = int(next(it))
            present[child] = 1
            unite(pid, child)
        houses[pid] = int(next(it))
        area[pid] = int(next(it))

    people = [0] * MAX_ID
    min_id = [MAX_ID] * MAX_ID
    tot_h = [0] * MAX_ID
    tot_a = [0] * MAX_ID

    for pid in range(MAX_ID):
        if not present[pid]:
            continue
        r = find(pid)
        people[r] += 1
        tot_h[r] += houses[pid]
        tot_a[r] += area[pid]
        if pid < min_id[r]:
            min_id[r] = pid

    fams = []
    for r in range(MAX_ID):
        if people[r] == 0:
            continue
        fams.append((min_id[r], people[r], tot_h[r], tot_a[r]))

    def cmp(a, b):
        lhs = a[3] * b[1]
        rhs = b[3] * a[1]
        if lhs != rhs:
            return -1 if lhs > rhs else 1
        return -1 if a[0] < b[0] else (1 if a[0] > b[0] else 0)

    fams.sort(key=cmp_to_key(cmp))

    out = [str(len(fams))]
    for mid, pp, hh, aa in fams:
        out.append("%04d %d %.3f %.3f" % (mid, pp, hh / pp, aa / pp))
    sys.stdout.write("\n".join(out) + "\n")


main()
