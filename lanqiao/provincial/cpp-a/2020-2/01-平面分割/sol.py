# 平面分割（596）：20 个圆 + 20 条直线最多分出的平面块数
CIRCLES, LINES = 20, 20
parts = 2
for i in range(2, CIRCLES + 1):
    parts += 2 * (i - 1)          # 第 i 个圆新增 2(i-1) 块
parts += 2 * CIRCLES              # 第一条直线与 20 个圆相交
for i in range(2, LINES + 1):
    parts += 2 * CIRCLES + i      # 第 i 条直线：40 + i 段

print(parts)
