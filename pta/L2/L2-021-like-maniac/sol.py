import sys
from functools import cmp_to_key


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n = int(data[0])
    pos = 1
    people = []
    for _ in range(n):
        name = data[pos].decode()
        pos += 1
        k = int(data[pos])
        pos += 1
        tags = data[pos:pos + k]
        pos += k
        people.append((name, len(set(tags)), k))

    def cmp(a, b):
        if a[1] != b[1]:
            return -1 if a[1] > b[1] else 1
        left = a[2] * b[1]
        right = b[2] * a[1]
        return (left > right) - (left < right)

    people.sort(key=cmp_to_key(cmp))
    out = []
    for i in range(3):
        out.append(people[i][0] if i < n else "-")
    sys.stdout.write(" ".join(out) + "\n")


main()
