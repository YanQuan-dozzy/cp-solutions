import sys


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    T = int(data[0])
    out = []
    p = 1
    for _ in range(T):
        a = int(data[p]); b = int(data[p + 1]); c = int(data[p + 2])
        p += 3
        if a * b == c:
            out.append("Lv Yan")
        elif a + b == c:
            out.append("Tu Dou")
        else:
            out.append("zhe du shi sha ya!")
    sys.stdout.write("\n".join(out) + ("\n" if out else ""))


main()
