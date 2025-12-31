import sys


def main():
    raw = sys.stdin.read()
    lines = raw.split("\n")
    out = []
    for i in range(11):
        line = lines[i] if i < len(lines) else ""
        out.append(str(line.count("m")))
    sys.stdout.write("".join(out) + "\n")


main()
