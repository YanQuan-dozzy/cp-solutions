import sys
from ctypes import c_int


def push_digit(v, d):
    """复刻 C 的 int 累加（32 位回绕）。"""
    return c_int(v * 10 + d).value


def main():
    text = sys.stdin.buffer.read().decode("utf-8", "replace")
    line = text.split("\n")[0].rstrip("\r")
    pos = line.find(" ")
    if pos < 0:
        a_part, b_part = line, ""
    else:
        a_part, b_part = line[:pos], line[pos + 1:].rstrip("\r")

    flag = flag2 = 0
    number1 = number2 = 0

    for ch in a_part:
        if ch < "0" or ch > "9":
            flag = 1
        else:
            number1 = push_digit(number1, ord(ch) - 48)
    if number1 > 1000 or number1 < 1:
        flag = 1

    if flag == 1:
        out = "? + "
    else:
        out = "%d + " % number1

    for ch in b_part:
        if ch < "0" or ch > "9":
            flag2 = 1
        else:
            number2 = push_digit(number2, ord(ch) - 48)
    if number2 > 1000 or number2 < 1:
        flag2 = 1

    if flag2 == 1:
        out += "? = ?"
    elif flag == 0 and flag2 == 0:
        out += "%d = %d" % (number2, number1 + number2)
    elif flag2 == 0 and flag == 1:
        out += "%d = ?" % number2
    sys.stdout.write(out)


main()
