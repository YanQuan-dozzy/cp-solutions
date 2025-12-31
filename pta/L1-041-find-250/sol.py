import sys

def main():
    data = sys.stdin.buffer.read().split()
    idx = 0
    while idx < len(data):
        if int(data[idx]) == 250:
            break
        idx += 1
    sys.stdout.write("%d\n" % (idx + 1))

main()
