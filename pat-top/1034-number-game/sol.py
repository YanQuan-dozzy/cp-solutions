import sys
from collections import deque

LO = -300000
HI = 300000
SZ = HI - LO + 1


def main():
    data = sys.stdin.buffer.read().split()
    idx = 0
    K = int(data[idx]); idx += 1
    out = []
    for _ in range(K):
        A = int(data[idx]); idx += 1
        B = int(data[idx]); idx += 1
        N = int(data[idx]); idx += 1
        dist = [-1] * SZ
        q = deque()
        s = A - LO
        dist[s] = 0
        q.append(s)
        while q:
            cur = q.popleft()
            if cur + LO == B:
                break
            cands = [cur + 1, cur - 1]
            mul = (cur + LO) * N
            if LO <= mul <= HI:
                cands.append(mul - LO)
            for nx in cands:
                if 0 <= nx < SZ and dist[nx] == -1:
                    dist[nx] = dist[cur] + 1
                    q.append(nx)
        out.append(str(dist[B - LO]))
    sys.stdout.write("\n".join(out) + "\n")


main()
