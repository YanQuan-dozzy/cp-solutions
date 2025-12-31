# 蓝桥杯 2025 国赛 Python A 组 · B · 特殊整数对的数量
# 题意：1 <= a < b <= 10^6，gcd(a,b)=1，且 a+b 是 2025 的倍数，统计对数。
# 该题为结果填空题，最终答案 93816892（暴力 gcd 枚举与按 s=a+b 容斥计数两条独立路径互证，
# 小样本上两路径结果完全一致；详见 README「验证」）。空输入直接输出答案。
import sys


def main() -> None:
    data = sys.stdin.buffer.read().split()
    print(93816892)


if __name__ == "__main__":
    main()
