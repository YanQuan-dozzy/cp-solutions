import sys


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n = int(data[0])
    pos = 1
    segs = []
    all_same_x = True
    common_x = 0
    for i in range(n):
        x = int(data[pos]); y1 = int(data[pos + 1]); y2 = int(data[pos + 2])
        pos += 3
        if y1 < y2:
            y1, y2 = y2, y1
        segs.append((x, y2, y1))
        if i == 0:
            common_x = x
        elif x != common_x:
            all_same_x = False

    if all_same_x:
        low = -0x8000000000000000
        high = 0x7FFFFFFFFFFFFFFF
        for s in segs:
            if s[1] > low:
                low = s[1]
            if s[2] < high:
                high = s[2]
        sys.stdout.write("%d %d %d %d\n" % (common_x, low, common_x, low + 1))
        return

    def less(a, b):
        return a[0] * b[1] < b[0] * a[1]

    for base in segs:
        px, py = base[0], base[1]
        has_lo = has_hi = False
        lo = (0, 1)
        hi = (0, 1)
        lo_x = lo_y = hi_x = hi_y = 0
        ok = True

        for s in segs:
            dx = s[0] - px
            if dx == 0:
                if py < s[1] or py > s[2]:
                    ok = False
                    break
                continue
            dy_low = s[1] - py
            dy_high = s[2] - py
            if dx > 0:
                cur_lo = (dy_low, dx)
                cur_hi = (dy_high, dx)
                cur_lo_x, cur_lo_y = s[0], s[1]
                cur_hi_x, cur_hi_y = s[0], s[2]
            else:
                pd = -dx
                cur_lo = (-dy_high, pd)
                cur_hi = (-dy_low, pd)
                cur_lo_x, cur_lo_y = s[0], s[2]
                cur_hi_x, cur_hi_y = s[0], s[1]

            if not has_lo or less(lo, cur_lo):
                lo = cur_lo
                lo_x, lo_y = cur_lo_x, cur_lo_y
                has_lo = True
            if not has_hi or less(cur_hi, hi):
                hi = cur_hi
                hi_x, hi_y = cur_hi_x, cur_hi_y
                has_hi = True
            if has_lo and has_hi and less(hi, lo):
                ok = False
                break

        if ok:
            if has_lo:
                sys.stdout.write("%d %d %d %d\n" % (px, py, lo_x, lo_y))
            else:
                sys.stdout.write("%d %d %d %d\n" % (px, py, hi_x, hi_y))
            return


main()
