import sys


def main():
    raw = sys.stdin.buffer.read()
    n_len = len(raw)
    p = 0

    def next_int():
        nonlocal p
        while p < n_len and raw[p] in (32, 9, 13, 10):
            p += 1
        sign = 1
        if p < n_len and raw[p] == 45:
            sign = -1
            p += 1
        v = 0
        while p < n_len and 48 <= raw[p] <= 57:
            v = v * 10 + (raw[p] - 48)
            p += 1
        return sign * v

    if not raw.strip():
        return
    n = next_int()
    m = next_int()

    heap = [0]
    for _ in range(n):
        x = next_int()
        heap.append(x)
        idx = len(heap) - 1
        while idx > 1 and heap[idx] < heap[idx // 2]:
            heap[idx], heap[idx // 2] = heap[idx // 2], heap[idx]
            idx //= 2

    pos = {}
    for i in range(1, n + 1):
        pos[heap[i]] = i

    while p < n_len and raw[p] != 10:
        p += 1
    p += 1

    out = []
    for _ in range(m):
        if p > n_len:
            break
        nl = raw.find(b"\n", p)
        if nl < 0:
            nl = n_len
        line = raw[p:nl]
        p = nl + 1

        nums = []
        for tok in line.split():
            t = tok[1:] if tok[:1] == b"-" else tok
            if t.isdigit():
                nums.append(int(tok))

        x = nums[0] if nums else 0
        if b"root" in line:
            ok = pos.get(x, 0) == 1
        elif b"siblings" in line:
            y = nums[1]
            px, py = pos.get(x, 0), pos.get(y, 0)
            ok = px != 1 and py != 1 and px // 2 == py // 2
        elif b"parent" in line:
            y = nums[1]
            ok = pos.get(x, 0) == pos.get(y, 0) // 2
        elif b"child" in line:
            y = nums[1]
            ok = pos.get(x, 0) // 2 == pos.get(y, 0)
        else:
            ok = False
        out.append("T" if ok else "F")
    sys.stdout.write("\n".join(out) + ("\n" if out else ""))


main()
