import sys


def main():
    data = sys.stdin.buffer.read().split()
    if len(data) < 2:
        return
    num_student = int(data[0])
    num_skill = int(data[1])
    total = 0
    for i in range(num_skill):
        total += int(data[2 + i])
    avg = total // num_student
    if avg < num_skill - 1:
        sys.stdout.write("0")
    elif avg == num_skill - 1:
        sys.stdout.write("%d" % (total % num_student))
    else:
        sys.stdout.write("%d" % num_student)


main()
