# A · 排列字母

> 2022 省赛 Python B 组 · 结果填空 · ★ · 排序
> 洛谷 [P12363](https://www.luogu.com.cn/problem/P12363)
> 答案：AAAEEEEEEHHHIIILLRRRSSTTWWWY

## 题面

> 官方题面取自蓝桥云课 [《第十三届蓝桥杯大赛软件赛省赛Python 大学 B 组》第 1 题（A 题）](https://www.lanqiao.cn/paper/3930/problem/2118/)，原文照录。

#### 问题描述

**本题为填空题，只需要算出结果后，在代码中使用输出语句将所填结果输出即可。**

小蓝要把一个字符串中的字母按其在字母表中的顺序排列。

例如，LANQIAO 排列后为 AAILNOQ。

又如，GOODGOODSTUDYDAYDAYUP 排列后为 AADDDDDGGOOOOPSTUUYYY。

请问对于以下字符串，排列之后字符串是什么？

WHERETHEREISAWILLTHEREISAWAY

## 思路

题目就是让把字符串按字母序重排。Python 里 `sorted` 对字符按 ASCII 升序排列，大写字母的 ASCII 正好等于字母表顺序，直接排序即可。

给定的串 `WHERETHEREISAWILLTHEREISAWAY` 共 28 个字符，统计后为
A×3、E×6、H×3、I×3、L×2、R×3、S×2、T×2、W×3、Y×1，拼起来就是

```
AAAEEEEEEHHHIIILLRRRSSTTWWWY
```

## 实现要点

- `"".join(sorted(s))` 一行搞定，复杂度 $O(n\log n)$，$n=28$。
- 结果填空题不需要读入，直接把排好序的字符串输出。

## 坑点

- 是**按字母序**排，不是按出现顺序去重。
- 数一下总数：28 个字符，输出也必须是 28 个（少了说明漏抄字符）。
- 不要手抄答案，容易少数一个 `E` 或 `W`；直接让程序排。

## 验证

```bash
python sol.py
# AAAEEEEEEHHHIIILLRRRSSTTWWWY
```

与题面给出的两个例子同样验证：`LANQIAO` → `AAILNOQ`，`GOODGOODSTUDYDAYDAYUP` → `AADDDDDGGOOOOPSTUUYYY`，`sorted` 都能复现；本题答案与网络题解一致（做法参考：直接排序，见[蓝桥云课《排列字母》真题练习](https://www.lanqiao.cn/courses/reports/1693707/)）。

## 文件

- `sol.py` —— 排序后输出本题答案
