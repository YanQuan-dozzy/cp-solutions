import sys
import heapq


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    pos = 0
    na = int(data[pos]); pos += 1

    a = {}
    heap = []
    for _ in range(na):
        e = int(data[pos]); c = int(data[pos + 1]); pos += 2
        a[e] = float(c)
        heapq.heappush(heap, -e)

    nb = int(data[pos]); pos += 1
    bexp = []
    bc = []
    for _ in range(nb):
        e = int(data[pos]); c = int(data[pos + 1]); pos += 2
        bexp.append(e)
        bc.append(float(c))

    deg_b = bexp[0]
    lead_b = bc[0]

    q = []  # (exp, coef)，指数严格递减

    while a:
        while heap and -heap[0] not in a:
            heapq.heappop(heap)
        if not heap:
            break
        e = -heap[0]
        if e < deg_b:
            break

        c = a[e] / lead_b
        sh = e - deg_b

        if q and q[-1][0] == sh:
            q[-1][1] += c
        else:
            q.append([sh, c])

        for j in range(nb):
            ne = bexp[j] + sh
            if ne in a:
                a[ne] -= c * bc[j]
            else:
                a[ne] = -c * bc[j]
                heapq.heappush(heap, -ne)

        del a[e]

    def fmt(terms):
        keep = [(e, c) for e, c in terms if abs(c) >= 0.05]
        if not keep:
            return "0 0 0.0"
        return "%d" % len(keep) + "".join(" %d %.1f" % (e, c) for e, c in keep)

    out = [fmt(q)]
    rem = sorted(a.items(), key=lambda kv: -kv[0])
    out.append(fmt(rem))
    sys.stdout.write("\n".join(out) + "\n")


main()
