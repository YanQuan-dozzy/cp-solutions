import re
import sys


def is_alnum(b):
    return 48 <= b <= 57 or 65 <= b <= 90 or 97 <= b <= 122


def main():
    raw = sys.stdin.buffer.read().split(b"\n")
    if not raw:
        return
    n = int(raw[0])
    out = []
    for idx in range(1, n + 1):
        s = raw[idx]
        if s.endswith(b"\r"):
            s = s[:-1]
        out.append(s)                       # 原样回显

        t = s.strip(b" ")
        c = b" ".join(p for p in t.split(b" ") if p)   # 压缩连续空格

        buf = bytearray()                   # 删掉标点前的空格
        for j, ch in enumerate(c):
            if ch == 32 and j + 1 < len(c) and not is_alnum(c[j + 1]):
                continue
            buf.append(ch)
        d = bytes(buf)

        buf = bytearray()                   # ? -> !，除 I 外小写
        for ch in d:
            if ch == 63:
                ch = 33
            elif ch != 73 and 65 <= ch <= 90:
                ch += 32
            buf.append(ch)
        d = bytes(buf)

        r = re.sub(rb"\bcan you\b", b"\x01", d)
        r = re.sub(rb"\bcould you\b", b"\x02", r)
        r = re.sub(rb"\bI\b", b"you", r)
        r = re.sub(rb"\bme\b", b"you", r)
        r = r.replace(b"\x01", b"I can").replace(b"\x02", b"I could")

        out.append(b"AI: " + r)

    sys.stdout.buffer.write(b"\n".join(out) + b"\n")


if __name__ == "__main__":
    main()
