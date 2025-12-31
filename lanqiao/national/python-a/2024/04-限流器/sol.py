# 蓝桥杯 2024 国赛 Python A 组 · D · 限流器
# 算法：按时间戳所在区间 [kN,(k+1)N) 分桶计数，每个桶内最多放行 M 次，
# 成功数 = 各桶 min(桶内次数, M) 之和。复杂度 O(L)。
import sys
from collections import defaultdict


def main() -> None:
    data = sys.stdin.buffer.read().split()
    n = int(data[0])
    m = int(data[1])
    length = int(data[2])
    cnt = defaultdict(int)
    for i in range(3, 3 + length):
        cnt[int(data[i]) // n] += 1
    ans = sum(min(c, m) for c in cnt.values())
    print(ans)


if __name__ == "__main__":
    main()
