import sys


def main():
    data = sys.stdin.buffer.read().split()
    if len(data) < 27:
        return
    S = data[0].decode()
    w = [int(v) for v in data[1:27]]

    cnt = [0] * 26
    for ch in S:
        cnt[ord(ch) - 97] += 1

    score = 0
    for i in range(26):
        score += cnt[i] * w[i]

    sys.stdout.write(" ".join(str(v) for v in cnt) + "\n" + str(score) + "\n")


main()
