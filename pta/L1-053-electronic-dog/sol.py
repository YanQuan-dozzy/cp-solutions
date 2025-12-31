import sys

def main():
    data = sys.stdin.buffer.read().split()
    total = int(data[0]) + int(data[1])
    sys.stdout.write("Wang!" * total + "\n")

main()
