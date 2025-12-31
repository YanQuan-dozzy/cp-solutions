import sys


def main():
    data = sys.stdin.buffer.read().decode("utf-8", "replace")
    lines = data.split("\n")
    a = lines[0].rstrip("\r") if len(lines) > 0 else ""
    b = lines[1].rstrip("\r") if len(lines) > 1 else ""

    drop = set(b)
    sys.stdout.write("".join(ch for ch in a if ch not in drop) + "\n")


main()
