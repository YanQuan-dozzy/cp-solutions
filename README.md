# cp-solutions

个人算法题解集，两套题集共 18 题。每题一个目录，内容固定为
**官方题面 → 题意压缩 → 思路 → 实现要点与坑点 → 验证 → 文件**，
附带可编译代码、官方样例、必要的暴力/对拍程序和随机数据生成器。

代码全部 C++17，在本机 GCC 16.2（MinGW-w64）下 `-O2` 编译；
每题都跑过官方样例并逐字比对（浮点题按 1e-6 校验）。

## 题目索引

### 一、团体程序设计天梯赛 · 练习集

题集 ID `994805046380707840`，L3 组（登顶级）。

| 题号 | 题目 | 考点 | 一句话思路 | 目录 |
| --- | --- | --- | --- | --- |
| L3-021 | 神坛 | 计算几何 | 枚举极点 + 极角排序；另有严格正确的旋转扫描版 | [`pta/L3-021-min-area-triangle`](pta/L3-021-min-area-triangle) |
| L3-022 | 地铁一日游 | 最短路 / 闭包 | Floyd + 每个点的可下车集合 + bitset 传递闭包 | [`pta/L3-022-metro-tour`](pta/L3-022-metro-tour) |
| L3-026 | 传送门 | 动态序列 / Splay | 传送门等价于"交换两条链的后缀"，Splay 维护并增量更新 Σx·f(x) | [`pta/L3-026-portal`](pta/L3-026-portal) |
| L3-027 | 可怜的复杂度 | 期望 / 容斥 / DP | 子串容斥 + 按出现顺序的划分 DP（状态 interning） | [`pta/L3-027-poor-complexity`](pta/L3-027-poor-complexity) |
| L3-032 | 所有 DFS 序的逆序对之和 | 组合计数 | 答案 = P·(A + B/2)，A 用 Euler 序 + BIT | [`pta/L3-032-dfs-order-inversions`](pta/L3-032-dfs-order-inversions) |
| L3-033 | 教科书般的亵渎 | 概率 / 状压 DP | 转化为"剩余血量恰为 1..M" + 掩码 DP + 贪心剪枝 | [`pta/L3-033-xiedu`](pta/L3-033-xiedu) |
| L3-034 | 超能力者大赛 | 模拟 / 最短路 | 按题意逐日模拟，(时间, 边数) 字典序 Floyd | [`pta/L3-034-superpower`](pta/L3-034-superpower) |
| L3-035 | 完美树 | 树形 DP | 子树黑点数只能是 ⌊s/2⌋/⌈s/2⌉，取 delta 最小的孩子 | [`pta/L3-035-perfect-tree`](pta/L3-035-perfect-tree) |
| L3-036 | 血染钟楼 | 计数 / 线段树 | 并集签名唯一 ⇔ 二维偏序，吉司机线段树 + BIT | [`pta/L3-036-blood-clocktower`](pta/L3-036-blood-clocktower) |
| L3-037 | 夺宝大赛 | BFS | 大本营反向 BFS + 按时间分桶，同刻 ≥2 支全灭 | [`pta/L3-037-duobao-dasai`](pta/L3-037-duobao-dasai) |
| L3-039 | 攀岩 | 计算几何 / 瓶颈路 | 三点最小覆盖圆 + min-max Dijkstra + MST 下界剪枝 | [`pta/L3-039-climbing`](pta/L3-039-climbing) |
| L3-040 | 人生就像一场旅行 | 最短路 | Floyd 维护 (最小旅费, 最大心情) 双关键字 | [`pta/L3-040-travel`](pta/L3-040-travel) |

### 二、PAT (Top Level) Practice

题集 ID `994805148990160896`，均为 35 分、英文题面。

| 题号 | 题目 | 考点 | 一句话思路 | 目录 |
| --- | --- | --- | --- | --- |
| 1007 | Red-black Tree | 树形 DP | 按黑高分层，左右子树卷积 | [`pat-top/1007-red-black-tree`](pat-top/1007-red-black-tree) |
| 1008 | Airline Routes | 强连通分量 | A↔B 可行 ⇔ 同一 SCC，迭代 Tarjan | [`pat-top/1008-airline-routes`](pat-top/1008-airline-routes) |
| 1009 | Triple Inversions | 树状数组 | 枚举中间元素，Σ 左大 × 右小 | [`pat-top/1009-triple-inversions`](pat-top/1009-triple-inversions) |
| 1010 | Lehmer Code | 树状数组 | 从右往左扫，查询名次前缀和 | [`pat-top/1010-lehmer-code`](pat-top/1010-lehmer-code) |
| 1011 | Cut Rectangles | 计算几何 | 枚举 8 种变换 × 贴合边，判定能否拼成轴对齐矩形 | [`pat-top/1011-cut-rectangles`](pat-top/1011-cut-rectangles) |
| 1013 | Image Segmentation | MST / 并查集 | Kruskal 变体，`w ≤ min(H(Cu), H(Cv))` 才合并 | [`pat-top/1013-image-segmentation`](pat-top/1013-image-segmentation) |

## 目录与体例

```
<题集>/<题号>-<slug>/
  README.md        题面、题意、思路、实现要点、验证、文件清单
  sol.cpp          题解（多版本加后缀：sol_opt / sol_sweep / sol_polar）
  brute.cpp        暴力 / 对拍程序（部分题目）
  gen.cpp          数据生成器（部分题目）
  samples/
    official*.in/out   官方样例（原样，未改动）
    sample*.in/out     自测 / 对拍用的小样例
```

README 的六节固定为：

1. **题面** —— 官方原文（题目描述 / 输入格式 / 输出格式 / 样例 / 数据范围），英文题保留英文；
2. **题意** —— 压缩成一段的中文重述，便于回看；
3. **思路** —— 怎么做、为什么对；
4. **实现要点** —— 坑、优化、常数细节（个别题目不需要，从略）；
5. **验证** —— 对拍组数、实测耗时、边界用例；
6. **文件** —— 本目录每个文件是什么。

## 编译与运行

```bash
g++ -O2 -std=c++17 -o sol sol.cpp
./sol < samples/official1.in
```

个别题目需要 C++17 的结构化绑定（如 L3-033）；L3-021 的两个版本分别对应
"PTA 数据可 AC"和"严格正确"，README 里已说明差异。

## 说明

* 题目版权归 PTA 及各题出题人所有。README 的「题面」一节摘录官方原文，
  只为离线复习方便；「题意」一节按实现整理，是压缩重述，两节互为对照。
* 官方样例全部用本仓库代码实跑比对通过；`sample*` 是自测数据，答案可能只覆盖部分情况。
* 已验证的结论（对拍组数、实测耗时）写在各题「验证」一节；未验证的地方会明确写"仅自测"。
* 仓库只收题目相关的内容：源码、样例、暴力与生成器。可执行文件、编译中间产物和
  大体量随机测试数据不入库。

## License

[MIT](LICENSE)
