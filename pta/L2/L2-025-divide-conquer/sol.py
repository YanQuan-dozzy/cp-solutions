import sys


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    pos = 0
    n = int(data[pos]); pos += 1
    m = int(data[pos]); pos += 1

    eu = [0] * m
    ev = [0] * m
    for i in range(m):
        eu[i] = int(data[pos])
        ev[i] = int(data[pos + 1])
        pos += 2

    k = int(data[pos]); pos += 1
    dead = bytearray(n + 1)
    out = []
    for _ in range(k):
        np = int(data[pos]); pos += 1
        cities = data[pos:pos + np]
        pos += np
        for c in cities:
            dead[int(c)] = 1
        ok = True
        for i in range(m):
            if not dead[eu[i]] and not dead[ev[i]]:
                ok = False
                break
        out.append("YES" if ok else "NO")
        for c in cities:
            dead[int(c)] = 0
    sys.stdout.write("\n".join(out) + ("\n" if out else ""))


main()
