# 蓝桥杯 2024 国赛 Python A 组 · C · 设置密码
# 算法：逐串统计大写/小写/数字/特殊字符四类是否出现，以及特殊字符去重种数；
# 按 强(3) > 中(2) > 弱(1) > 不合法(0) 的优先级判定。复杂度 O(Σ|S|)。
import sys

SPECIAL = set("~!@#$%^&*()_")


def main() -> None:
    data = sys.stdin.buffer.read().split()
    t = int(data[0])
    out = []
    for k in range(1, t + 1):
        s = data[k].decode()
        upper = lower = digit = special = False
        sp = set()
        valid = True
        for ch in s:
            if ch.isupper():
                upper = True
            elif ch.islower():
                lower = True
            elif ch.isdigit():
                digit = True
            elif ch in SPECIAL:
                special = True
                sp.add(ch)
            else:  # 允许字符之外的一律不合法
                valid = False
                break
        if not valid:
            out.append("0")
            continue
        types = sum((upper, lower, digit, special))
        n = len(s)
        if n >= 12 and (types == 4 or (types == 3 and special and len(sp) >= 3)):
            out.append("3")
        elif n >= 8 and types >= 2:
            out.append("2")
        elif n >= 6:
            out.append("1")
        else:
            out.append("0")
    sys.stdout.write("\n".join(out))


if __name__ == "__main__":
    main()
