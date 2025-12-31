import sys

sys.setrecursionlimit(1_000_000)

pre = []
post = []


def build(l, r, mir):
    if l > r:
        return True
    root = pre[l]
    i = l + 1
    if not mir:
        while i <= r and pre[i] < root:
            i += 1
        j = i
        while j <= r and pre[j] >= root:
            j += 1
    else:
        while i <= r and pre[i] >= root:
            i += 1
        j = i
        while j <= r and pre[j] < root:
            j += 1
    if j <= r:
        return False
    if not build(l + 1, i - 1, mir):
        return False
    if not build(i, r, mir):
        return False
    post.append(root)
    return True


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n = int(data[0])
    global pre, post
    pre = [int(x) for x in data[1:1 + n]]
    post = []

    if not build(0, n - 1, False):
        post = []
        if not build(0, n - 1, True):
            sys.stdout.write("NO\n")
            return
    sys.stdout.write("YES\n" + " ".join(map(str, post)) + "\n")


main()
