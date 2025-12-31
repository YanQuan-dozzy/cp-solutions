import sys
from collections import deque
from decimal import Decimal, getcontext

getcontext().prec = 50


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    pos = 0
    n = int(data[pos]); pos += 1
    z = Decimal(data[pos].decode()); pos += 1
    r = Decimal(data[pos].decode()); pos += 1

    children = [[] for _ in range(n)]
    mult = [1] * n
    for i in range(n):
        k = int(data[pos]); pos += 1
        if k == 0:
            mult[i] = int(data[pos]); pos += 1
        else:
            children[i] = [int(data[pos + j]) for j in range(k)]
            pos += k

    factor = Decimal(1) - r / Decimal(100)

    power = [Decimal(0)] * n
    power[0] = z

    answer = Decimal(0)
    q = deque([0])
    while q:
        u = q.popleft()
        if not children[u]:
            answer += power[u] * mult[u]
        else:
            pu = power[u]
            for v in children[u]:
                power[v] = pu * factor
                q.append(v)

    sys.stdout.write("%d\n" % int(answer))


main()
