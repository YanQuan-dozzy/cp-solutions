import sys


def ends_ong(w):
    if w and w[-1] in ",.":
        w = w[:-1]
    return len(w) >= 3 and w.endswith("ong")


def main():
    data = sys.stdin.buffer.read().decode("utf-8", "replace")
    data = data.replace("\r\n", "\n").replace("\r", "\n")
    lines = data.split("\n")

    n = int(lines[0].strip())
    out = []
    for t in range(n):
        line = lines[1 + t] if 1 + t < len(lines) else ""
        words = line.split()          # 等价于 stringstream >>，多空格会被折叠

        comma = -1
        for i, w in enumerate(words):
            if w.endswith(","):
                comma = i
                break

        if comma < 0 or not ends_ong(words[comma]) or not ends_ong(words[-1]):
            out.append("Skipped")
            continue

        kept = words[:max(0, len(words) - 3)]
        out.append(" ".join(kept) + " qiao ben zhong.")

    sys.stdout.write("\n".join(out) + "\n")


main()
