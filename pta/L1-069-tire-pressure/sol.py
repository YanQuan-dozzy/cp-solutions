import sys


def main():
    data = sys.stdin.buffer.read().split()
    a = [0] + [int(x) for x in data[:4]]
    pre_max = int(data[4])
    diff_max = int(data[5])

    a_max = 0
    for i in range(1, 5):
        if a_max < a[i]:
            a_max = a[i]

    count1, t1 = 0, 0
    for i in range(1, 5):
        if a_max - a[i] > diff_max:
            count1 += 1
        if count1 == 1:
            t1 = i
            count1 = 2

    count2, t2 = 0, 6
    for i in range(1, 5):
        if a[i] < pre_max:
            count2 += 1
        if count2 == 1:
            t2 = i
            count2 = 2

    if count1 == 0 and count2 == 0:
        out = "Normal"
    elif count1 == 2 and count2 == 0:
        out = "Warning: please check #%d!" % t1
    elif count2 == 2 and count1 == 0:
        out = "Warning: please check #%d!" % t2
    elif count2 == 2 and count1 == 2 and t1 == t2:
        out = "Warning: please check #%d!" % t2
    elif count1 > 2 or count2 > 2:
        out = "Warning: please check all the tires!"
    else:
        out = ""            # 忠实照抄 sol.cpp：其余组合不输出任何内容
    sys.stdout.write(out)


if __name__ == "__main__":
    main()
