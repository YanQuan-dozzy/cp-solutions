import sys

def main():
    n = int(sys.stdin.buffer.read().split()[0])
    cn = 1
    m = 1
    while m < n:
        m = 10 * m + 1
        cn += 1
    digits = []
    while True:
        digits.append(ord('0') + m // n)
        if m % n == 0:
            break
        m = (m % n) * 10 + 1
        cn += 1
    sys.stdout.write(bytes(digits).decode() + " %d" % cn)

main()
