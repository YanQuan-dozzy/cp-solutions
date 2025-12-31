import sys


def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    it = iter(data)
    N = int(next(it))
    M = int(next(it))
    K = int(next(it))
    a = [int(next(it)) for _ in range(N)]

    pos = 0
    box = []          # 小盒子，当作栈
    branch = []
    ans = []

    while True:
        if not branch:
            if box:
                branch.append(box.pop())
            elif pos < N:
                branch.append(a[pos])
                pos += 1
            else:
                break
        else:
            last = branch[-1]
            inserted = False
            end_branch = False

            if box and box[-1] <= last:
                branch.append(box.pop())
                inserted = True
            else:
                if pos < N:
                    x = a[pos]
                    if x <= last:
                        branch.append(x)
                        pos += 1
                        inserted = True
                    elif len(box) < M:
                        box.append(x)
                        pos += 1
                    else:
                        end_branch = True
                else:
                    end_branch = True

            if inserted and len(branch) == K:
                end_branch = True
            if end_branch:
                ans.append(branch)
                branch = []

    sys.stdout.write("\n".join(" ".join(map(str, b)) for b in ans) + ("\n" if ans else ""))


main()
