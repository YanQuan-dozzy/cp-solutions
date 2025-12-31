import sys


def main():
    sys.setrecursionlimit(1_000_000)
    s = sys.stdin.buffer.readline().decode().rstrip("\r\n")
    pos = 0
    out = []

    def parse():
        nonlocal pos
        if s[pos] == '(':
            pos += 1                      # '('
            left, left_leaf = parse()
            op = s[pos]
            pos += 1
            right, right_leaf = parse()
            pos += 1                      # ')'
            if left_leaf:
                out.append(left)
            out.append(op)
            if right_leaf:
                out.append(right)
            out.append("\n")
            return "", False

        st = pos
        while pos < len(s) and s[pos].isdigit():
            pos += 1
        return s[st:pos], True

    parse()
    sys.stdout.write("".join(out))


main()
