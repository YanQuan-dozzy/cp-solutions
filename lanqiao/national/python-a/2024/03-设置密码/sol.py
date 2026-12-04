# 蓝桥杯 2024 国赛 Python A 组 · C · 设置密码
# 规则：字符只允许 大写/小写/数字/特殊字符("~!@#$%^&*()_") 四类，否则整串不合法（输出 0）。
#   强(3)：长度 >= 12 且四类齐全，或长度 >= 12 且只出现三类同时特殊字符种类 >= 3；
#   中(2)：长度 >= 8 且至少两类；
#   弱(1)：长度 >= 6；
#   否则 0。按 3 > 2 > 1 的优先级判定。
# 实现要点：按行读入（密码里可能出现空格），字符类别严格按 ASCII 判定，不使用 str.isupper 等
#   可能把非 ASCII 字符判成类别的接口。复杂度 O(Σ|S|)。
import sys

SPECIAL = set("~!@#$%^&*()_")


def main() -> None:
    data = sys.stdin.buffer.read().split(b"\n")
    if not data:
        return
    t = int(data[0].strip())
    out = []
    for k in range(1, t + 1):
        if k < len(data):
            s = data[k]
        else:
            s = b""
        if s.endswith(b"\r"):
            s = s[:-1]
        upper = lower = digit = special = False
        sp = set()
        valid = True
        for ch in s:
            if 65 <= ch <= 90:
                upper = True
            elif 97 <= ch <= 122:
                lower = True
            elif 48 <= ch <= 57:
                digit = True
            else:
                c = chr(ch)
                if c in SPECIAL:
                    special = True
                    sp.add(c)
                else:
                    valid = False       # 出现非法字符
                    break
        if not valid:
            out.append("0")
            continue
        types = upper + lower + digit + special
        n = len(s)
        if n >= 12 and (types == 4 or (types == 3 and len(sp) >= 3)):
            out.append("3")
        elif n >= 8 and types >= 2:
            out.append("2")
        elif n >= 6:
            out.append("1")
        else:
            out.append("0")
    sys.stdout.write("\n".join(out) + "\n")


if __name__ == "__main__":
    main()
