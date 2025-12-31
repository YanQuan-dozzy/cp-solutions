import sys

WORDS = ["ling", "yi", "er", "san", "si", "wu", "liu", "qi", "ba", "jiu"]


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    s = data[0].decode()

    out = []
    if s[0] == '-':
        out.append("fu")
        s = s[1:]
    for ch in s:
        out.append(WORDS[ord(ch) - 48])
    sys.stdout.write(" ".join(out))


main()
