import sys


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    p = 0
    k = int(data[p]); p += 1
    n = 1 << k

    lose = [0] * (2 * n)
    mx = [0] * (2 * n)
    win = [0] * (2 * n)

    for i in range(1, k + 1):
        cnt = 1 << (k - i)
        start = cnt
        for j in range(cnt):
            lose[start + j] = int(data[p]); p += 1

    w = int(data[p]); p += 1

    for v in range(n - 1, 0, -1):
        mx[v] = max(lose[v], mx[2 * v], mx[2 * v + 1])

    ok = True
    win[1] = w

    v = 1
    while v < n and ok:
        W = win[v]
        L = lose[v]

        if W < L or mx[v] > W:
            ok = False
            break

        if W == L:
            win[2 * v] = win[2 * v + 1] = W
        else:
            left_can_be_low = mx[2 * v] <= L
            right_can_be_low = mx[2 * v + 1] <= L

            if left_can_be_low:
                win[2 * v] = L
                win[2 * v + 1] = W
            elif right_can_be_low:
                win[2 * v] = W
                win[2 * v + 1] = L
            else:
                ok = False
        v += 1

    if not ok:
        sys.stdout.write("No Solution\n")
        return

    sys.stdout.write(" ".join(str(win[i]) for i in range(n, 2 * n)) + "\n")


main()
