# cp-solutions

个人算法题解集。每道题一个目录，包含**题意整理、思路推导、复杂度、实现细节与踩坑、
验证方式、可编译的代码和样例**，方便日后复习，也希望对路过的同学有用。

代码以 C++17 为主（L3-024 另附 Rust 等价实现，2020 L3-3 另附 C/Rust 对照实现）。
C++ 代码在本机 GCC 16.2（MinGW-w64）下以 `-O2` 编译、通过样例与随机对拍验证；
C/Rust 对照实现的编译方式见对应题目录的 README。

## 题目索引

### PTA 团体程序设计天梯赛

| 题目 | 考点 | 一句话思路 | 目录 |
| --- | --- | --- | --- |
| L3-021 神坛 | 计算几何 | 枚举极点 + 极角排序；另有严格正确的旋转扫描版 | [`pta/L3-021-min-area-triangle`](pta/L3-021-min-area-triangle) |
| L3-022 地铁一日游 | 最短路 / 闭包 | Floyd + 每个点的可下车集合 + bitset 传递闭包 | [`pta/L3-022-metro-tour`](pta/L3-022-metro-tour) |
| L3-024 Oriol和David | 启发式搜索 / 双人路径规划 | 随机重启 + 2-opt\\* 后缀交换 + ILS，最小化双人 makespan | [`pta/L3-024-oriol-david`](pta/L3-024-oriol-david) |
| L3-033 教科书般的亵渎 | 概率 / 状压 DP | 转化为"剩余血量恰为 1..M" + 掩码 DP + 贪心剪枝 | [`pta/L3-033-xiedu`](pta/L3-033-xiedu) |
| L3-034 超能力者大赛 | 模拟 / 最短路 | 按题意逐日模拟，(时间, 边数) 字典序 Floyd | [`pta/L3-034-superpower`](pta/L3-034-superpower) |
| L3-036 血染钟楼 | 计数 / 线段树 | 并集签名唯一 ⇔ 二维偏序，吉司机线段树 + BIT | [`pta/L3-036-blood-clocktower`](pta/L3-036-blood-clocktower) |
| L3-039 攀岩 | 计算几何 / 瓶颈路 | 三点最小覆盖圆 + min-max Dijkstra + MST 下界剪枝 | [`pta/L3-039-climbing`](pta/L3-039-climbing) |
| L3-040 人生就像一场旅行 | 最短路 | Floyd 维护 (最小旅费, 最大心情) 双关键字 | [`pta/L3-040-travel`](pta/L3-040-travel) |
| 2020 L3-3 可怜的复杂度 | 期望 / 容斥 | 子串容斥 + 划分 DP；优化版复用状态自动机 + 前缀和 | [`pta/2020-L3-3-poor-complexity`](pta/2020-L3-3-poor-complexity) |
| 夺宝大赛 | BFS | 大本营反向 BFS + 按时间分桶，同刻 ≥2 支全灭 | [`pta/duobao-dasai`](pta/duobao-dasai) |
| L1-116 普及赛排名 | 简单计数 | 统计评级分 < 1700 的人数 | [`pta/L1-116-pujisai-rank`](pta/L1-116-pujisai-rank) |
| L1-120 智慧文本编辑器 | 字符串模拟 | 查找前 3 次 / 整串插入 / 区间翻转 | [`pta/L1-120-smart-editor`](pta/L1-120-smart-editor) |

### PAT / 其他

| 题目 | 考点 | 一句话思路 | 目录 |
| --- | --- | --- | --- |
| 红黑树计数 | 树形 DP | 按黑高分层，左右子树卷积 | [`pat/red-black-tree-count`](pat/red-black-tree-count) |
| 航线往返查询 | 强连通分量 | A↔B 可行 ⇔ 同一 SCC，迭代 Tarjan | [`misc/airline-roundtrip`](misc/airline-roundtrip) |
| 图像分割 | MST / 并查集 | Kruskal + `w ≤ min(H(Cu), H(Cv))` 判据 | [`misc/image-segmentation`](misc/image-segmentation) |
| 三元逆序对 | 树状数组 | 枚举中间元素，Σ 左大 × 右小 | [`misc/triple-inversions`](misc/triple-inversions) |
| 切矩形 | 计算几何 | 枚举 8 种变换 × 贴合边，判定轴对齐矩形 | [`misc/cut-rectangle`](misc/cut-rectangle) |
| 完美树 | 树形 DP | 子树黑点数只能是 ⌊s/2⌋/⌈s/2⌉，取 delta 最小的孩子 | [`misc/perfect-tree`](misc/perfect-tree) |
| DFS 序逆序对之和 | 组合计数 | 答案 = P·(A + B/2)，A 用 Euler 序 + BIT | [`misc/dfs-order-inversions`](misc/dfs-order-inversions) |
| 传送门 | 动态序列 | 半边节点拆环 + 带翻转 Treap 维护相邻乘积 | [`misc/portal`](misc/portal) |
| Lehmer 码 | 树状数组 | 从右往左扫，查询名次前缀和 | [`misc/lehmer-code`](misc/lehmer-code) |
| 国际关系模型（切比雪夫距离和） | 闭式求和 | 正方形层计数 + min 多项式求和，O(nm) | [`misc/influence-chebyshev-distance`](misc/influence-chebyshev-distance) |

## 目录结构

```
pta/<题号>-<slug>/
  README.md        题意、思路、复杂度、坑点、验证
  sol.cpp          题解（若有多个版本会加后缀，如 sol_opt / sol_sweep）
  sol_opt.c        可选的 C 对照实现
  sol_opt.rs       可选的 Rust 对照实现
  brute.cpp        暴力 / 对拍程序（部分题目）
  gen.cpp          数据生成器（部分题目）
  samples/         sample*.in / sample*.out
```

## 编译与运行

```bash
g++ -O2 -std=c++17 -o sol sol.cpp
./sol < samples/sample1.in

# 可选的 C / Rust 对照实现
gcc -O2 -std=c11 -o sol_opt_c sol_opt.c
rustc -O sol_opt.rs -o sol_opt_rs
```

个别题目（如 L3-033）需要 C++17 的结构化绑定；L3-021 的两个版本分别对应
"PTA 数据可 AC"和"严格正确"，README 里有说明。

## 说明

* 题目版权归 PTA / 出题人所有。本仓库中的"题意"是按题面与实现整理的**重述**，
  便于离线阅读，不是官方原文；样例若为自测数据会在该题 README 中注明。
* 已验证的结论（对拍组数、实测耗时）写在各题 README 的"验证"一节；
  未做验证的地方会明确写"仅自测"，不夸大。
* 仓库只收题目相关的内容：源码、样例、暴力与生成器。可执行文件、编译中间产物和
  大体量随机测试数据不入库。

## License

[MIT](LICENSE)
