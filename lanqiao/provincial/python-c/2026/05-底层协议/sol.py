# 蓝桥杯 2026 省赛 Python C 组 · E · 底层协议
# 算法：按余数分类，r 与 2026−r 互斥、r=0 与 r=1013 类内互斥（各至多取 1 个），其余取较多的一侧；
#       用「完整周期 q + 余数」批量算每类个数。复杂度 O(2026)
import sys

M = 2026


def main() -> None:
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n = int(data[0])

    q, rem = divmod(n, M)

    def cnt(r: int) -> int:            # 1..n 中余数为 r 的个数
        if r == 0:
            return q
        return q + (1 if r <= rem else 0)

    ans = 0
    if cnt(0) > 0:                     # 余数 0：类内两两相加就是 2026 的倍数，至多 1 个
        ans += 1
    if cnt(M // 2) > 0:                # 余数 1013：同理，至多 1 个
        ans += 1
    for r in range(1, M // 2):         # 互补对 (r, 2026−r) 只能二选一，取个数多的一侧
        ans += max(cnt(r), cnt(M - r))
    print(ans)


if __name__ == "__main__":
    main()
