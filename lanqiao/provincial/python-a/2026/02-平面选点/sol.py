# 蓝桥杯 2026 省赛 Python A 组 · B · 平面选点
# 算法：面积 = |叉积|/2，为整数 ⇔ 叉积为偶；按 (x 奇偶, y 奇偶) 四类计数，
#       从全部点对 C(M,2) 里扣掉叉积为奇的跨类点对；复杂度 O(1)


def main():
    N = 2027                                   # 坐标 0..2026，共 2027 个取值
    xe = (N + 1) // 2                          # 偶坐标个数 1014
    xo = N // 2                                # 奇坐标个数 1013
    cnt = [[xe * xe - 1, xe * xo],             # (偶,偶) 要去掉原点 A
           [xo * xe, xo * xo]]                 # [x 奇偶][y 奇偶]
    tot = N * N - 1                            # 去掉 A 之后的可选点数
    cells = [(0, 0), (0, 1), (1, 0), (1, 1)]
    odd_pairs = 0
    for i in range(4):
        px, py = cells[i]
        for j in range(i, 4):
            qx, qy = cells[j]
            if (px * qy + qx * py) % 2 == 0:   # 叉积为偶，不扣
                continue
            if i == j:
                c = cnt[px][py]
                odd_pairs += c * (c - 1) // 2
            else:
                odd_pairs += cnt[px][py] * cnt[qx][qy]
    print(tot * (tot - 1) // 2 - odd_pairs)    # 5277593321988


if __name__ == "__main__":
    main()
