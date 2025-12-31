import sys

INT32_MASK = 0xFFFFFFFF


def main():
    data = sys.stdin.buffer.read().split()
    n, m = int(data[0]), int(data[1])

    # 忠实照抄 sol.cpp：每轮把 t 重置为 1 再连乘，最终就是 (n+m)!；int 按 32 位回绕
    t = 1
    for i in range(1, n + m + 1):
        t = 1
        for j in range(1, i + 1):
            t = (t * j) & INT32_MASK
        if t >= 0x80000000:
            t -= 0x100000000

    sys.stdout.write(str(t))


if __name__ == "__main__":
    main()
