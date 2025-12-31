import sys

def main():
    s = sys.stdin.buffer.read().decode().strip()
    month, day, year = s.split("-")
    sys.stdout.write("%04d-%02d-%02d\n" % (int(year), int(month), int(day)))

main()
