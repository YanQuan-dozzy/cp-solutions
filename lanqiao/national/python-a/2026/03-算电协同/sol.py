# 蓝桥杯 2026 国赛 Python A 组 · C · 算电协同
# 算法：先刻画满足 Fib(x+y)=Fib(x)+Fib(y) 的值对：
#   1) 一端为 0：(0, y) 恒成立；
#   2) 两端都非 0 时，仅 (1,2)、(1,3) 两对（枚举 + 斐波那契恒等式可证）。
# 维护各能效值的个数 cnt[v]，每次查询 O(1) 统计三类配对；复杂度 O(q)
import sys

MOD = 998244353  # 本题配对数不要求取模，保留常量仅作备注


def main():
    data = sys.stdin.buffer.read().split()
    q = int(data[0])
    cnt = {}
    total = 0
    idx = 1
    out = []
    for _ in range(q):
        op = int(data[idx])
        if op == 3:
            c0 = cnt.get(0, 0)
            c1 = cnt.get(1, 0)
            c2 = cnt.get(2, 0)
            c3 = cnt.get(3, 0)
            # 0 内部两两配对 + 0 与非 0 配对 + 1 与 {2,3} 配对
            ans = c0 * (c0 - 1) // 2 + c0 * (total - c0) + c1 * (c2 + c3)
            out.append(str(ans))
            idx += 1
        else:
            k = int(data[idx + 1])
            v = int(data[idx + 2])
            idx += 3
            if op == 1:
                cnt[v] = cnt.get(v, 0) + k
                total += k
            else:  # op == 2：不足 k 则全部移除
                old = cnt.get(v, 0)
                rem = min(k, old)
                if old == rem:
                    cnt.pop(v, None)
                else:
                    cnt[v] = old - rem
                total -= rem
    sys.stdout.write("\n".join(out))


if __name__ == "__main__":
    main()
