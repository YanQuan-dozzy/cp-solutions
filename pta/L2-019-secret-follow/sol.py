import sys


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    pos = 0
    n = int(data[pos]); pos += 1

    followed = set()
    for _ in range(n):
        followed.add(data[pos].decode())
        pos += 1

    m = int(data[pos]); pos += 1

    likes = []
    total = 0
    for _ in range(m):
        sid = data[pos].decode()
        cnt = int(data[pos + 1])
        pos += 2
        likes.append((sid, cnt))
        total += cnt

    ans = [sid for sid, cnt in likes if cnt * m > total and sid not in followed]

    if not ans:
        sys.stdout.write("Bing Mei You\n")
    else:
        ans.sort()
        sys.stdout.write("\n".join(ans) + "\n")


main()
