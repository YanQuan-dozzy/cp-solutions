import sys


def main():
    data = sys.stdin.buffer.read().split()
    if len(data) < 2:
        return
    a = int(data[0])
    ch = data[1].decode()

    b = (a + 1) // 2
    sys.stdout.write((ch * a + "\n") * b)


main()
