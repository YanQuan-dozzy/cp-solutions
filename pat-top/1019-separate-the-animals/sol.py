import sys


def main():
    data = sys.stdin.buffer.read().split()
    idx = 0
    n = int(data[idx]); idx += 1
    m = int(data[idx]); idx += 1
    k = int(data[idx]); idx += 1
    h = int(data[idx]); idx += 1
    cells = n * m
    grid = []
    for r in range(n):
        row = data[idx].decode(); idx += 1
        grid.append(row)

    animal = [0] * cells
    animal_mask = 0
    for r in range(n):
        for c in range(m):
            if grid[r][c] == 'O':
                animal[r * m + c] = 1
                animal_mask |= 1 << (r * m + c)

    full = (1 << cells) - 1
    nb = [0] * cells
    for r in range(n):
        for c in range(m):
            i = r * m + c
            if r:
                nb[i] |= 1 << ((r - 1) * m + c)
            if r + 1 < n:
                nb[i] |= 1 << ((r + 1) * m + c)
            if c:
                nb[i] |= 1 << (r * m + c - 1)
            if c + 1 < m:
                nb[i] |= 1 << (r * m + c + 1)

    def flood(seed, open_):
        region = seed
        front = seed
        while front:
            nxt = 0
            t = front
            while t:
                b = t & (-t)
                nxt |= nb[b.bit_length() - 1]
                t ^= b
            nxt &= open_ & ~region
            if not nxt:
                break
            region |= nxt
            front = nxt
        return region

    def evaluate(mask):
        open_ = full & ~mask
        if not open_:
            return False
        visited = 0
        holes = 0
        while True:
            rem = open_ & ~visited
            if not rem:
                break
            b = rem & (-rem)
            reg = flood(b, open_)
            visited |= reg
            touch = False
            t = reg
            while t:
                bb = t & (-t)
                i = bb.bit_length() - 1
                t ^= bb
                r, c = i // m, i % m
                if r == 0 or c == 0 or r == n - 1 or c == m - 1:
                    touch = True
                    break
            if not touch:
                holes += 1
            if bin(reg & animal_mask).count("1") > 1:
                return False
        return holes == h

    seen = set()
    stack = []
    for s in range(cells):
        if (animal_mask >> s) & 1:
            continue
        mk = 1 << s
        if mk not in seen:
            seen.add(mk)
            stack.append(mk)

    answer = 0
    while stack:
        mk = stack.pop()
        sz = bin(mk).count("1")
        if sz == k:
            if evaluate(mk):
                answer += 1
            continue
        frontier = 0
        t = mk
        while t:
            b = t & (-t)
            frontier |= nb[b.bit_length() - 1]
            t ^= b
        frontier &= full & ~mk & ~animal_mask
        while frontier:
            b = frontier & (-frontier)
            frontier ^= b
            nm = mk | b
            if nm not in seen:
                seen.add(nm)
                stack.append(nm)

    sys.stdout.write(f"{answer}\n")


main()
