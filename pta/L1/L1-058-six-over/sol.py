import sys


def main():
    raw = sys.stdin.buffer.read()
    line = raw.split(b"\n", 1)[0]
    if line.endswith(b"\r"):
        line = line[:-1]
    s = line.decode("utf-8", "replace")

    out = []
    cnt = 0
    for ch in s:
        if ch == "6":
            cnt += 1
        else:
            if cnt > 9:
                out.append("27")
            elif cnt > 3:
                out.append("9")
            else:
                out.append("6" * cnt)
            cnt = 0
            out.append(ch)
    # 串尾结算
    if cnt > 9:
        out.append("27")
    elif cnt > 3:
        out.append("9")
    else:
        out.append("6" * cnt)

    sys.stdout.write("".join(out))


main()
