import sys


def main():
    data = sys.stdin.buffer.read().decode("utf-8", "replace")
    lines = data.split("\n")
    if not lines:
        return
    idx = 0
    n = int(lines[idx].strip())
    idx += 1

    vals = []
    while len(vals) < n:
        vals.extend(lines[idx].split())
        idx += 1
    vals = [int(x) for x in vals[:n]]

    left = [-1] * n
    right = [-1] * n
    par = [-1] * n
    dep = [0] * n
    pos = {}

    for i in range(n):
        pos[vals[i]] = i
        if i == 0:
            continue
        cur = 0
        p = -1
        x = vals[i]
        while cur != -1:
            p = cur
            if x < vals[cur]:
                if left[cur] == -1:
                    left[cur] = i
                    break
                cur = left[cur]
            else:
                if right[cur] == -1:
                    right[cur] = i
                    break
                cur = right[cur]
        par[i] = p
        dep[i] = dep[p] + 1

    rest = vals[n:]
    if rest:
        m = rest[0]
    else:
        m = int(lines[idx].strip())
        idx += 1

    out = []
    for line in lines[idx:idx + m]:
        nums = []
        for tok in line.split():
            t = tok
            if t[:1].isdigit() or (len(t) > 1 and t[0] == "-" and t[1].isdigit()):
                try:
                    nums.append(int(t))
                except ValueError:
                    pass
        ok = False
        if "root" in line:
            if nums:
                a = pos.get(nums[0], -1)
                ok = a >= 0 and par[a] == -1
        elif "siblings" in line:
            if len(nums) >= 2:
                a = pos.get(nums[0], -1)
                b = pos.get(nums[1], -1)
                ok = a >= 0 and b >= 0 and par[a] != -1 and par[a] == par[b]
        elif "parent" in line:
            if len(nums) >= 2:
                a = pos.get(nums[0], -1)
                b = pos.get(nums[1], -1)
                ok = a >= 0 and b >= 0 and par[b] == a
        elif "left child" in line:
            if len(nums) >= 2:
                a = pos.get(nums[0], -1)
                b = pos.get(nums[1], -1)
                ok = a >= 0 and b >= 0 and left[b] == a
        elif "right child" in line:
            if len(nums) >= 2:
                a = pos.get(nums[0], -1)
                b = pos.get(nums[1], -1)
                ok = a >= 0 and b >= 0 and right[b] == a
        elif "same level" in line:
            if len(nums) >= 2:
                a = pos.get(nums[0], -1)
                b = pos.get(nums[1], -1)
                ok = a >= 0 and b >= 0 and dep[a] == dep[b]
        out.append("Yes" if ok else "No")

    if out:
        sys.stdout.write("\n".join(out) + "\n")


main()
