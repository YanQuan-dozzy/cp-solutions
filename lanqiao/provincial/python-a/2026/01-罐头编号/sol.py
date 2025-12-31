# 蓝桥杯 2026 省赛 Python A 组 · A · 罐头编号
# 算法：「不含 0 的数」按位数分段后与 9 进制一一对应（每位加 1 的偏置），逐段扣掉整段个数再转 9 进制；复杂度 O(log n)


def main():
    n = 1234567890321          # 第 n 罐
    block = 9                  # 当前位数共有 9^len 个合法编号
    length = 1
    while n > block:           # 扣掉所有更短的位数段
        n -= block
        block *= 9
        length += 1
    # 段内第 n 个（1 起）：把 n-1 写成 length 位的 9 进制，每一位再加 1
    x = n - 1
    digits = []
    for _ in range(length):
        digits.append(chr(ord('1') + x % 9))
        x //= 9
    print(''.join(reversed(digits)))   # 4329564255776


if __name__ == "__main__":
    main()
