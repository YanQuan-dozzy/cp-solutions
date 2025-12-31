import sys


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    s = data[0].decode()

    seen = [False] * 10
    for ch in s:
        seen[ord(ch) - 48] = True
    arr = [d for d in range(9, -1, -1) if seen[d]]
    pos = {d: i for i, d in enumerate(arr)}

    out = ["int[] arr = new int[]{" + ",".join(map(str, arr)) + "};\n",
           "int[] index = new int[]{" + ",".join(str(pos[ord(ch) - 48]) for ch in s) + "};\n"]
    sys.stdout.write("".join(out))


main()
