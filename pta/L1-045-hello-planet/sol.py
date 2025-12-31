import sys

def main():
    data = sys.stdin.buffer.read().split()
    sys.stdout.write("Hello %s\n" % data[0].decode())

main()
