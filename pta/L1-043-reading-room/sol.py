import sys

def main():
    data = sys.stdin.buffer.read().split()
    p = 0
    n = int(data[p]); p += 1
    out = []
    for _ in range(n):
        borrowed = {}
        start = {}
        count = 0
        total = 0
        while p < len(data):
            bid = int(data[p]); p += 1
            if p + 1 >= len(data):
                break
            key = data[p]; p += 1
            hhmm = data[p]; p += 1
            if bid == 0:
                break
            hh_s, mm_s = hhmm.split(b":")
            t = int(hh_s) * 60 + int(mm_s)
            if key == b'S':
                borrowed[bid] = True
                start[bid] = t
            elif key == b'E':
                if borrowed.get(bid, False):
                    count += 1
                    total += t - start[bid]
                    borrowed[bid] = False
        average = (total + count // 2) // count if count > 0 else 0
        out.append("%d %d" % (count, average))
    sys.stdout.write("\n".join(out) + "\n")

main()
