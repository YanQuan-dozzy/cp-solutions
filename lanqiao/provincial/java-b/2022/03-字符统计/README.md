# C · 字符统计

> 2022 省赛 Java B 组 · 编程 · ★★ · 计数
> 洛谷 [P13930](https://www.luogu.com.cn/problem/P13930)
> 验证：官方样例 1/1 通过

## 题面

> 官方题面取自蓝桥云课 [《第十三届蓝桥杯大赛软件赛省赛Java 大学 B 组》第 3 题（C 题）](https://www.lanqiao.cn/paper/3876/problem/2142/)，原文照录。

#### 问题描述

给定一个只包含大写字母的字符出 $S$, 请你输出其中出现次数最多的字符。

如果有多个字母均出现了最多次, 按字母表顺序依次输出所有这些字母。

#### 输入格式

一个只包含大写字母的字等串 $S$.

#### 输出格式

若干个大写字母，代表答案。

#### 样例输入

```text
BABBACAC
```

#### 样例输出

```text
AB
```

#### 评测用例规模与约定

对于 $100 \\%$ 的评测用例, $1 \leq|S| \leq 10^{6}$.

## 思路

只有 26 个大写字母，开一个长度 26 的桶统计频次，扫一遍取最大值 `best`，再按 `A..Z` 的顺序把所有 `cnt[i] == best` 的字母拼起来输出。字母序天然对应下标递增，所以不用额外排序。复杂度 $O(|S|)$。

## 实现要点

- $|S|\le 10^6$，用 `BufferedReader.read(char[])` 分块读，避免构造超长字符串。
- 逐字符判断 `'A' <= c <= 'Z'`，顺手滤掉行尾换行。
- 输出用 `StringBuilder` 一次 `println`。

## 坑点

- 用 `Scanner.next()` 读 $10^6$ 长度字符串会明显偏慢，稳妥用缓冲流。
- 有多个字母并列最多时要**全部输出**且按字母序（样例 `BABBACAC` 中 A、B 都是 3 次，答案是 `AB` 而不是 `A`）。
- 别把换行符也统计进去。

## 验证

```bash
javac -encoding UTF-8 -d . sol.java && java sol < samples/official1.in
# AB
```

官方样例 1/1 通过（`.tmp/check_jp.py java-b 2022` 报告 `03-字符统计 official1.in: PASS`）。

## 文件

- `sol.java`
- `samples/official1.in` / `.out`
