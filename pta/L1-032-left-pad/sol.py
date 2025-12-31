import sys

def main():
    raw = sys.stdin.buffer.read()
    nl = raw.find(b"\n")
    if nl < 0:
        return
    head = raw[:nl].split()
    n = int(head[0])
    fill = head[1].decode()[:1]
    rest = raw[nl + 1:]
    eol = rest.find(b"\n")
    line = rest if eol < 0 else rest[:eol]
    if line.endswith(b"\r"):
        line = line[:-1]
    s = line.decode("utf-8", "replace")

    out = sys.stdout.buffer
    if len(s) >= n:
        out.write(s[len(s) - n:].encode("utf-8"))
    else:
        out.write((fill * (n - len(s))).encode("utf-8") + s.encode("utf-8") + b"\n")

main()
