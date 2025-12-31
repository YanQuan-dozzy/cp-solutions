import sys


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n = int(data[0])
    d = float(data[1])
    stock = [float(x) for x in data[2:2 + n]]
    price = [float(x) for x in data[2 + n:2 + 2 * n]]

    order = sorted(range(n), key=lambda i: price[i] / stock[i], reverse=True)

    rem = d
    ans = 0.0
    for i in order:
        if rem <= 0:
            break
        take = stock[i] if stock[i] < rem else rem
        ans += take * (price[i] / stock[i])
        rem -= take

    sys.stdout.write("%.2f\n" % ans)


main()
