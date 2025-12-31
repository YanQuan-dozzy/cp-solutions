# J · 本质上升序列

> 2020 国赛 C/C++ A 组 · 结果填空 · ★★★★ · 洛谷 [P8727](https://www.luogu.com.cn/problem/P8727)
> 组别：C/C++ A 组

## 题面

> 官方题面取自洛谷 [P8727](https://www.luogu.com.cn/problem/P8727)，原文照录。

#### 【问题描述】

小蓝特别喜欢单调递增的事物。

在一个字符串中，如果取出若干个字符，将这些字符按照在字符串中的顺序排列后是单调递增的，则成为这个字符串中的一个单调递增子序列。

例如，在字符串 lanqiao 中，如果取出字符 $\mathrm{n}$ 和 $\mathrm{q}$，则 $\mathrm{nq}$ 组成一个单调递增子序列。类似的单调递增子序列还有 Inq、i、ano 等等。

小蓝发现，有些子序列虽然位置不同，但是字符序列是一样的，例如取第二个字符和最后一个字符可以取到 $\mathrm{ao}$，取最后两个字符也可以取到 ao。小蓝认为他们并没有本质不同。

对于一个字符串，小蓝想知道，本质不同的递增子序列有多少个?

例如，对于字符串 lanqiao,本质不同的递增子序列有 $21$  个。它们分别是 l、a、n、q、i、o、ln、an、lq、aq、nq、ai、lo、ao、no、io、lnq、 anq。

请问对于以下字符串（共 $200$  个小写英文字母，分四行显示)：(如果你把以下文字复制到文本文件中，请务必检查复制的内容是否与文档中的一致。在试题目录下有一个文件 inc.txt,内容与下面的文本相同）

```
tocyjkdzcieoiodfpbgcncsrjbhmugdnojjddhllnofawllbhf
iadgdcdjstemphmnjihecoapdjjrprrqnhgccevdarufmliqij
gihhfgdcmxvicfauachlifhafpdccfseflcdgjncadfclvfmad
vrnaaahahndsikzssoywakgnfjjaihtniptwoulxbaeqkqhewl
```

本质不同的递增子序列有多少个?

#### 【答案提交】

这是一道结果填空的题，你只需要算出结果后提交即可。本题的结果为一个整数，在提交答案时只填写这个整数，填写多余的内容将无法得分。

## 题意

统计给定字符串中本质不同的单调递增子序列个数（位置不同但字符序列相同算同一个）。

## 思路

设 $f_i$ 为以第 $i$ 个字符结尾的本质不同递增子序列数。对每个 $j<i$：$s_j<s_i$ 时把 $f_j$ 继承过来；$s_j=s_i$ 时减去 $f_j$，剔除同一字符序列的重复计数。答案为 $\sum_i f_i$。

## 实现要点

- $O(n^2)$ 双层枚举，$n=200$。
- 结果可能较大，使用 `long long`。
- 字符串四行按顺序拼接进程序内。

## 坑点

- 重复子序列必须减去同字符之前的 $f_j$，而不是把 $f_i$ 置零。
- 严格递增：相等字符不能接在后面。

## 验证

- 用样例串 `lanqiao` 校验得到 $21$，与题面一致；
- 两条独立 DP（$O(n^2)$ 位置 DP、前缀和优化 DP）对 $200$ 字符串互证一致。

最终答案为 **3616159**。

## 文件

- `sol.cpp`：结尾字符 DP + 重复去重，输出 3616159。
