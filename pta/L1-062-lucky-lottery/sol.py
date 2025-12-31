import sys


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n = int(data[0])
    out = []
    for i in range(1, n + 1):
        s = data[i]
        front = (s[0] - 48) + (s[1] - 48) + (s[2] - 48)
        back = (s[3] - 48) + (s[4] - 48) + (s[5] - 48)
        out.append("You are lucky!" if front == back else "Wish you good luck.")
    sys.stdout.write("\n".join(out) + ("\n" if out else ""))


if __name__ == "__main__":
    main()
