import sys
from collections import defaultdict


def main():
    data = sys.stdin.buffer.read().split(b"\n", 1)
    n = int(data[0].split()[0])
    text = data[1].rstrip(b"\r\n")
    L = len(text)
    if n > L:
        # 官方数据保证有解，这里仅防御
        sys.stdout.buffer.write(b"\n 0\n")
        return

    MOD = (1 << 61) - 1
    B = 131131
    ph = [0] * (L + 1)
    pb = [1] * (L + 1)
    for i, ch in enumerate(text):
        ph[i + 1] = (ph[i] * B + ch) % MOD
        pb[i + 1] = pb[i] * B % MOD

    def get(i):
        return (ph[i + n] - ph[i] * pb[n]) % MOD

    counts = defaultdict(int)
    first_pos = {}
    for i in range(L - n + 1):
        h = get(i)
        counts[h] += 1
        if h not in first_pos:
            first_pos[h] = i

    best_cnt = max(counts.values())

    best_sub = None
    for h, c in counts.items():
        if c != best_cnt:
            continue
        sub = bytes(text[first_pos[h]:first_pos[h] + n])
        if best_sub is None or sub < best_sub:
            best_sub = sub

    sys.stdout.buffer.write(best_sub + b" " + str(best_cnt).encode() + b"\n")


main()
