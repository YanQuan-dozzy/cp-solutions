# L1-101 别再来这么多猫娘了！

| 项目 | 内容 |
| --- | --- |
| 题集 | 团体程序设计天梯赛 · 练习集 |
| 题号 | L1-101 |
| 考点 | 字符串 / 替换 |
| 代码 | `sol.cpp`（C++17）/ `sol.c`（C11）/ `sol.py`（Python 3） |
| 复杂度 | O(N·|s|) |

## 题面

> 官方入口：<https://pintia.cn/problem-sets/994805046380707840/exam/problems/type/7?problemSetProblemId=1781658570803388420>（L1-101 别再来这么多猫娘了！）
> 时限 400 ms / 内存 65536 KB；本题 15 分，作者 DAI, Longao
> 题面版权归 PTA 及出题人所有，此处仅作个人复习摘录。

### 题目描述

以 GPT 技术为核心的人工智能系统出现后迅速引领了行业的变革，不仅用于大量的语言工作（如邮件编写或文章生成等工作），还被应用在一些较特殊的领域——例如去年就有同学尝试使用 ChatGPT 作弊并被当场逮捕（全校被取消成绩）。相信聪明的你一定不会犯一样的错误！

言归正传，对于 GPT 类的 AI，一个使用方式受到不少年轻用户的欢迎——将 AI 变成猫娘：

<br/>

![image.png](~/44165688-7919-4455-9f69-4ab68b0a42c3.png)
*部分公司使用 AI 进行网络营销，网友同样乐于使用“变猫娘”的方式进行反击。注意：图中内容与题目无关，如无法看到图片不影响解题。*

<br/>

当然，由于训练数据里并不区分道德或伦理倾向，因此如果不加审查，AI 会生成大量的、不一定符合社会公序良俗的内容。尽管关于这个问题仍有争论，但至少在比赛中，我们还是期望 AI 能用于对人类更有帮助的方向上，少来一点猫娘。

因此你的工作是实现一个审查内容的代码，用于对 AI 生成的内容的初步审定。更具体地说，你会得到一段由大小写字母、数字、空格及 ASCII 码范围内的标点符号的文字，以及若干个违禁词以及警告阈值，你需要首先检查内容里有多少违禁词，如果少于阈值个，则简单地将违禁词替换为```<censored>```；如果大于等于阈值个，则直接输出一段警告并输出有几个违禁词。

### 输入格式

输入第一行是一个正整数 N (1 ≤ N ≤ 100)，表示违禁词的数量。接下来的 N 行，每行一个长度不超过 10 的、只包含大小写字母、数字及 ASCII 码范围内的标点符号的单词，表示应当屏蔽的违禁词。
然后的一行是一个非负整数 k (0 ≤ k ≤ 100)，表示违禁词的阈值。
最后是一行不超过 5000 个字符的字符串，表示需要检查的文字。
从左到右处理文本，违禁词则按照输入顺序依次处理；对于有重叠的情况，无论计数还是替换，查找完成后从违禁词末尾继续处理。

### 输出格式

如果违禁词数量小于阈值，则输出替换后的文本；否则先输出一行一个数字，表示违禁词的数量，然后输出```He Xie Ni Quan Jia!```。

### 样例

输入（样例 1）：
```text
5
MaoNiang
SeQing
BaoLi
WeiGui
BuHeShi
4
BianCheng MaoNiang ba! WeiGui De Hua Ye Keyi Shuo! BuYao BaoLi NeiRong.
```

输出（样例 1）：
```text
BianCheng <censored> ba! <censored> De Hua Ye Keyi Shuo! BuYao <censored> NeiRong.
```

输入（样例 2）：
```text
5
MaoNiang
SeQing
BaoLi
WeiGui
BuHeShi
3
BianCheng MaoNiang ba! WeiGui De Hua Ye Keyi Shuo! BuYao BaoLi NeiRong.
```

输出（样例 2）：
```text
3
He Xie Ni Quan Jia!
```

输入（样例 3）：
```text
2
AA
BB
3
AAABBB
```

输出（样例 3）：
```text
<censored>A<censored>B
```

输入（样例 4）：
```text
2
AB
BB
3
AAABBB
```

输出（样例 4）：
```text
AA<censored><censored>
```

输入（样例 5）：
```text
2
BB
AB
3
AAABBB
```

输出（样例 5）：
```text
AAA<censored>B
```

## 题意

给定 N 个违禁词、阈值 k 和一段文本：命中违禁词少于 k 个时把它们替换成 `<censored>`；否则先输出命中个数，再输出 `He Xie Ni Quan Jia!`。

## 思路

按输入顺序逐个违禁词在文本中查找并全部替换（`find` + 继续从替换位置之后找），同时计数；最后按命中数与阈值的大小关系决定输出形式。

## 实现要点
- 替换后要从**替换文本之后**继续查找，否则会死循环；
- 阈值 k 可能为 0，此时任何文本都算违规；
- 大小写敏感，`MaoNiang` 与 `maoniang` 不是一回事。

## 验证

本地 `g++ -O2 -std=c++17` 编译通过，官方样例 5 组全部通过。

三个版本（g++ -O2 -std=c++17 / gcc -O2 -std=c11 / CPython 3.13）在官方样例 5 组上输出逐行一致。

## 文件

```
README.md  题面、思路、实现要点与验证记录
sol.cpp    题解（本人在 PTA 的 AC 提交）
sol.c      C11 实现（`strstr` + `memmove` 原地剪切替换，全局大缓冲）
sol.py     Python 3 实现（`str.find` 循环计数，`str.replace` 统一还原）
samples/   官方样例 5 组（official1、official2、official3、official4、official5）
```
