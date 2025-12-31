# 蓝桥杯 2025 省赛 Python B 组 · A · 攻击次数
# 算法：逐回合模拟（三名英雄同回合各自攻击一次），直到血量 <= 0；复杂度 O(回合数)
import sys


def main():
    hp = 2025
    r = 0
    while hp > 0:
        r += 1
        dmg = 5                                    # 第一个英雄
        dmg += 15 if r % 2 == 1 else 2             # 第二个英雄：奇数回合 15，偶数回合 2
        dmg += 2 if r % 3 == 1 else (10 if r % 3 == 2 else 7)  # 第三个英雄
        hp -= dmg
    print(r)


if __name__ == "__main__":
    main()
