import sys


def main():
    data = sys.stdin.buffer.read().split()
    n, k, s = int(data[0]), int(data[1]), int(data[2])

    normal_cnt = [0] * 291
    answer = 0
    p = 3
    for _ in range(n):
        tianti = int(data[p])
        pat = int(data[p + 1])
        p += 2
        if tianti < 175:
            continue
        if pat >= s:
            answer += 1
        else:
            normal_cnt[tianti] += 1

    for score in range(175, 291):
        answer += min(normal_cnt[score], k)

    sys.stdout.write("%d\n" % answer)


if __name__ == "__main__":
    main()
