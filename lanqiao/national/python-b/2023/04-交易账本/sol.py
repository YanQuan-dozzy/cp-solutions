# 蓝桥杯 2023 国赛 Python B 组 · D · 交易账本
# 算法：UTXO 账本校验。维护未花费输出字典 (txId, 输出序号) -> 金额，按交易顺序处理：
#   1) 普通输入引用的输出必须存在且尚未被花费，且不能引用尚未发生的交易；
#   2) 扣减被花费的输出并累计输入金额；
#   3) 校验本笔输入总额等于输出总额；
#   4) 把本笔交易的新输出记入未花费集合。
# 特殊交易输入为 (-1,-1)，由系统直接造钱，不参与上述校验。
# 复杂度 O(M·(inCount+outCount))，空间 O(M·outCount)。
import sys


def main() -> None:
    data = sys.stdin.buffer.read().split()
    p = 0
    T = int(data[p]); p += 1
    answer = []

    for _ in range(T):
        N = int(data[p]); M = int(data[p + 1]); p += 2
        utxo = {}
        valid = True

        for tx in range(M):
            inc = int(data[p]); p += 1
            in_total = 0
            is_special = False
            for _ in range(inc):
                f = int(data[p]); o = int(data[p + 1]); p += 2
                if f == -1 and o == -1:
                    is_special = True  # 系统特殊输入，由系统直接造钱
                    continue
                if f >= tx:  # 引用了未发生（或当前）交易
                    valid = False
                key = (f, o)
                if key in utxo:
                    in_total += utxo.pop(key)
                else:
                    valid = False

            outc = int(data[p]); p += 1
            out_total = 0
            outputs = []
            for _ in range(outc):
                acc = int(data[p]); val = int(data[p + 1]); p += 2
                out_total += val
                outputs.append((acc, val))

            # 特殊交易由系统造钱，不校验输入/输出总额是否相等
            if not is_special and valid and in_total != out_total:
                valid = False

            for idx, (_, val) in enumerate(outputs):
                utxo[(tx, idx)] = val

        answer.append("YES" if valid else "NO")

    sys.stdout.write("\n".join(answer))


if __name__ == "__main__":
    main()
