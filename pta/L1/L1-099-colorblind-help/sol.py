import sys


def main():
    data = sys.stdin.buffer.read().split()
    if len(data) < 2:
        return
    A = int(data[0]); B = int(data[1])
    out = []
    if B:
        out.append("-")
        out.append("move" if A == 1 else "stop")
    else:
        if A:
            if A == 2:
                out.append("-")
                out.append("stop")
            else:
                out.append("dudu")
                out.append("move")
        else:
            out.append("biii")
            out.append("stop")
    sys.stdout.write("\n".join(out))


main()
