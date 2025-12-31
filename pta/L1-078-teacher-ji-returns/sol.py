import sys


def main():
    lines = sys.stdin.buffer.read().splitlines()
    n, m = (int(x) for x in lines[0].split())
    out = []
    for i in range(n):
        problem = lines[1 + i]
        if b"qiandao" in problem or b"easy" in problem:
            continue
        if m == 0:
            out.append(problem)
            sys.stdout.buffer.write(b"\n".join(out) + b"\n")
            return
        m -= 1
    sys.stdout.buffer.write(b"Wo AK le\n")


if __name__ == "__main__":
    main()
