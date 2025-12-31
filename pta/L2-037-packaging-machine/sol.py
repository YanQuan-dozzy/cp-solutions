import sys


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    pos = 0
    n = int(data[pos]); pos += 1
    m = int(data[pos]); pos += 1
    smax = int(data[pos]); pos += 1

    tracks = data[pos:pos + n]
    pos += n
    ptr = [0] * n
    basket = []
    out = []

    while pos < len(data):
        btn = int(data[pos]); pos += 1
        if btn == -1:
            break
        if btn == 0:
            if basket:
                out.append(basket.pop())
        else:
            i = btn - 1
            if i < 0 or i >= n or ptr[i] >= m:
                continue
            if len(basket) == smax:
                out.append(basket.pop())
            basket.append(tracks[i][ptr[i]:ptr[i] + 1])
            ptr[i] += 1

    sys.stdout.write(b"".join(out).decode() + "\n")


main()
