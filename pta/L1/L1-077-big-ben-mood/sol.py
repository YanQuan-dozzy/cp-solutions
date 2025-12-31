import sys


def main():
    data = sys.stdin.buffer.read().split()
    mood = [int(x) for x in data[:24]]
    out = []
    for tok in data[24:]:
        t = int(tok)
        if t < 0 or t > 23:
            break
        out.append("%d %s" % (mood[t], "Yes" if mood[t] > 50 else "No"))
    sys.stdout.write("\n".join(out) + ("\n" if out else ""))


if __name__ == "__main__":
    main()
