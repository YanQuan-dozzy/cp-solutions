import sys

def main():
    data = sys.stdin.buffer.read().split()
    price = int(data[0]); discount = int(data[1])
    sys.stdout.write("%.2f" % (price * discount * 0.1))

main()
