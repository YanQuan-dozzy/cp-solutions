import sys


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n = int(data[0])
    pts = []
    pos = 1
    for _ in range(n):
        pts.append((int(data[pos]), int(data[pos + 1])))
        pos += 2

    def cross(a, b, c):
        return (b[0] - a[0]) * (c[1] - a[1]) - (b[1] - a[1]) * (c[0] - a[0])

    st = []
    for i in range(n):
        while len(st) >= 2 and cross(pts[st[-2]], pts[st[-1]], pts[i]) <= 0:
            st.pop()
        st.append(i)

    sys.stdout.write(str(len(st) - 1) + "\n")


main()
