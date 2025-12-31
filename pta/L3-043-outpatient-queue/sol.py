#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""L3-043 门诊预约排队系统 —— Python 版

与 C++ 版同思路：按实际时间 t 推进，老人(>=80) 与普通患者各用一个最小堆
（元素为 (预约号, 下标)）；预约号正好等于 t 的患者优先，其次老人队首，最后
普通队首；无人可叫时把 t 跳到下一位患者的到达时间。被叫走的人用 served
标记做惰性删除，整体 O(n log n)。
"""
import sys
from heapq import heappush, heappop


def main() -> None:
    data = sys.stdin.buffer.read().split()
    if not data:
        return

    n = int(data[0])
    arrival = [0] * n
    booked = [0] * n
    age = [0] * n
    pid = [b""] * n
    owner = [-1] * (n + 1)

    pos = 1
    for i in range(n):
        arrival[i] = int(data[pos])
        booked[i] = int(data[pos + 1])
        pid[i] = data[pos + 2]
        age[i] = int(data[pos + 3])
        pos += 4
        owner[booked[i]] = i

    served = bytearray(n)
    elder = []      # (预约号, 下标)，按预约号升序
    normal = []

    out = []
    p = 0
    done = 0
    t = 1

    while done < n:
        while p < n and arrival[p] <= t:
            item = (booked[p], p)
            if age[p] >= 80:
                heappush(elder, item)
            else:
                heappush(normal, item)
            p += 1

        who = -1
        if 1 <= t <= n:
            o = owner[t]
            if o != -1 and not served[o] and arrival[o] <= t:
                who = o

        if who == -1:
            while elder and served[elder[0][1]]:
                heappop(elder)
            if elder:
                who = elder[0][1]
            else:
                while normal and served[normal[0][1]]:
                    heappop(normal)
                if normal:
                    who = normal[0][1]

        if who == -1:
            if p < n:          # 队列空：时间直接跳到下一次到达
                t = arrival[p]
                continue
            break

        served[who] = 1
        out.append(str(t).encode() + b" " + pid[who])
        done += 1
        t += 1

    sys.stdout.buffer.write(b"\n".join(out) + b"\n")


if __name__ == "__main__":
    main()
