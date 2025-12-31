import sys


def main():
    data = sys.stdin.buffer.read().split()
    if len(data) < 2:
        return
    A = int(data[0]); B = int(data[1])
    age = B - A
    if age > 250:
        msg = "jiu ting tu ran de..."
    elif age <= 0:
        msg = "hai sheng ma?"
    else:
        msg = "nin tai cong ming le!"
    sys.stdout.write("%d\n%s\n" % (age, msg))


main()
