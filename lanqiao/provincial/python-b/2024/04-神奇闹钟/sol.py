# 蓝桥杯 2024 省赛 Python B 组 · D · 神奇闹钟
# 算法：把时间换成距 1970-01-01 00:00:00 的秒数，向下取整到 x 分钟的倍数再换回；复杂度 O(T)
import sys
from datetime import datetime, timedelta

EPOCH = datetime(1970, 1, 1)


def main() -> None:
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    t = int(data[0])
    out = []
    for i in range(t):
        # 时间格式里含空格，会被切成 date 与 time 两个 token
        s = (data[1 + 3 * i] + b" " + data[2 + 3 * i]).decode()
        x = int(data[3 + 3 * i])
        dt = datetime.strptime(s, "%Y-%m-%d %H:%M:%S")
        delta = dt - EPOCH
        secs = delta.days * 86400 + delta.seconds     # 用整数秒，避免浮点误差
        step = x * 60
        secs = secs // step * step                    # 不晚于给定时间的最近一次响铃
        out.append((EPOCH + timedelta(seconds=secs)).strftime("%Y-%m-%d %H:%M:%S"))
    sys.stdout.write("\n".join(out))


if __name__ == "__main__":
    main()
