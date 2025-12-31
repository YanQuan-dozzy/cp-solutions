import sys


def main():
    raw = sys.stdin.read()
    lines = raw.split("\n")
    lines = [ln[:-1] if ln.endswith("\r") else ln for ln in lines]

    p = 0
    n = int(lines[p].strip()); p += 1
    words = []
    for _ in range(n):
        words.append(lines[p] if p < len(lines) else "")
        p += 1

    m = int(lines[p].strip()) if p < len(lines) else 0
    p += 1

    if m == 0:
        sys.stdout.write("0\nHe Xie Ni Quan Jia!")
        return

    s = lines[p] if p < len(lines) else ""

    cnt = 0
    for w in words:
        if not w:
            continue
        while True:
            i = s.find(w)
            if i < 0:
                break
            cnt += 1
            s = s[:i] + "-_-" + s[i + len(w):]

    if cnt >= m:
        sys.stdout.write("%d\nHe Xie Ni Quan Jia!" % cnt)
        return

    s = s.replace("-_-", "<censored>")
    sys.stdout.write(s)


main()
