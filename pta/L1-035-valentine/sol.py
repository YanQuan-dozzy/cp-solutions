import sys

def main():
    data = sys.stdin.buffer.read().split()
    names = [None] * 15
    i = 1
    while i < 15 and i - 1 < len(data):
        tok = data[i - 1].decode()
        names[i] = tok
        if tok[0] == '.':
            break
        i += 1
    if i - 1 < 2:
        sys.stdout.write("Momo... No one is for you ...")
    elif i - 1 < 14:
        sys.stdout.write("%s is the only one for you..." % names[2])
    else:
        sys.stdout.write("%s and %s are inviting you to dinner..." % (names[2], names[14]))

main()
