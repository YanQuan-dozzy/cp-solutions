# 蓝桥杯 2023 省赛 Python B 组 · B · 硬币兑换
# 面值 i 的硬币有 i 枚；两枚新币 (a,b) 可换一枚面值 a+b 的旧币。
# 想让面值 V 的硬币最多：用 (i, V-i) 配对，i < V/2 时贡献 min(i, V-i) = i，
# i == V/2 时贡献 floor((V/2)/2)。对所有 V 取最大。
best = 0
LIM = 2023
for V in range(2, 2 * LIM + 1):
    s = 0
    for i in range(1, (V + 1) // 2):
        if V - i <= LIM:
            s += min(i, V - i)
    if V % 2 == 0 and V // 2 <= LIM:
        s += (V // 2) // 2
    best = max(best, s)
print(best)      # 682425
