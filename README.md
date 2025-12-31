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
| L3-010 是否完全二叉搜索树 | 二叉搜索树 / 完全二叉树 | 堆式编号，最大下标等于 N | [`pta/L3-010-complete-bst`](pta/L3-010-complete-bst) |
| L3-011 直捣黄龙 | 最短路 / Dijkstra | 距离、城镇数、歼敌数三关键字 + 路径计数 | [`pta/L3-011-battle-through`](pta/L3-011-battle-through) |
| L3-012 水果忍者 | 计算几何 | 枚举下端点，维护斜率区间，分数精确比较 | [`pta/L3-012-fruit-ninja`](pta/L3-012-fruit-ninja) |
| L3-013 非常弹的球 | 物理 / 等比数列 | 45° 最远，总距离为等比级数 | [`pta/L3-013-bouncy-ball`](pta/L3-013-bouncy-ball) |
| L3-014 周游世界 | 最短路 / 状态图 | 线路出现位置建图，乘车 `(1,0)`、换乘 `(0,1)` | [`pta/L3-014-around-the-world`](pta/L3-014-around-the-world) |
| L3-016 二叉搜索树的结构 | BST / 字符串解析 | 值映射结点，按父子关系判断六类陈述 | [`pta/L3-016-bst-structure`](pta/L3-016-bst-structure) |
| L3-018 森森美图 | Dijkstra / 计算几何 | 叉积分半平面，两侧各跑一次最短路 | [`pta/L3-018-sensensen-photo`](pta/L3-018-sensensen-photo) |
| L3-019 代码排版 | 递归下降 / 字符串 | 解析控制结构，普通语句读到分号换行 | [`pta/L3-019-code-formatting`](pta/L3-019-code-formatting) |
| L3-021 神坛 | 计算几何 | 枚举极点 + 极角排序；另有严格正确的旋转扫描版 | [`pta/L3-021-min-area-triangle`](pta/L3-021-min-area-triangle) |
| L3-022 地铁一日游 | 最短路 / 闭包 | Floyd + 每个点的可下车集合 + bitset 传递闭包 | [`pta/L3-022-metro-tour`](pta/L3-022-metro-tour) |
| L3-024 Oriol和David | 启发式搜索 / 双人路径规划 | 随机重启 + 2-opt\\* 后缀交换 + ILS，最小化双人 makespan | [`pta/L3-024-oriol-david`](pta/L3-024-oriol-david) |
| L3-029 还原文件 | 字符串匹配 / 哈希 + 回溯 | 双模哈希匹配断口子串，回溯拼接；相邻纸条共享一个角点 | [`pta/L3-029-restore-file`](pta/L3-029-restore-file) |
| L3-033 教科书般的亵渎 | 概率 / 状压 DP | 转化为"剩余血量恰为 1..M" + 掩码 DP + 贪心剪枝 | [`pta/L3-033-xiedu`](pta/L3-033-xiedu) |
| L3-034 超能力者大赛 | 模拟 / 最短路 | 按题意逐日模拟，(时间, 边数) 字典序 Floyd | [`pta/L3-034-superpower`](pta/L3-034-superpower) |
| L3-036 血染钟楼 | 计数 / 线段树 | 并集签名唯一 ⇔ 二维偏序，吉司机线段树 + BIT | [`pta/L3-036-blood-clocktower`](pta/L3-036-blood-clocktower) |
| L3-039 攀岩 | 计算几何 / 瓶颈路 | 三点最小覆盖圆 + min-max Dijkstra + MST 下界剪枝 | [`pta/L3-039-climbing`](pta/L3-039-climbing) |
| L3-040 人生就像一场旅行 | 最短路 | Floyd 维护 (最小旅费, 最大心情) 双关键字 | [`pta/L3-040-travel`](pta/L3-040-travel) |
| L3-042 污染大亨 | 树 / 状压 DP | 反向枚举 + 同构子树压缩，按状态缓存整条天数向量 | [`pta/L3-042-pollution-tycoon`](pta/L3-042-pollution-tycoon) |
| 2020 L3-3 可怜的复杂度 | 期望 / 容斥 | 子串容斥 + 划分 DP；优化版复用状态自动机 + 前缀和 | [`pta/2020-L3-3-poor-complexity`](pta/2020-L3-3-poor-complexity) |
| 夺宝大赛 | BFS | 大本营反向 BFS + 按时间分桶，同刻 ≥2 支全灭 | [`pta/duobao-dasai`](pta/duobao-dasai) |
| L1-116 普及赛排名 | 简单计数 | 统计评级分 < 1700 的人数 | [`pta/L1-116-pujisai-rank`](pta/L1-116-pujisai-rank) |
| L1-120 智慧文本编辑器 | 字符串模拟 | 查找前 3 次 / 整串插入 / 区间翻转 | [`pta/L1-120-smart-editor`](pta/L1-120-smart-editor) |
| L2-008 最长对称子串 | 字符串 / 中心扩展 | 枚举奇偶中心向两侧扩展 | [`pta/L2-008-longest-symmetric`](pta/L2-008-longest-symmetric) |
| L2-009 抢红包 | 模拟 / 排序 | 净收入排序；整数拆出元与分避免浮点误差 | [`pta/L2-009-red-envelope`](pta/L2-009-red-envelope) |
| L2-011 玩转二叉树 | 二叉树 / 层序 | 中序 + 前序重建，先右后左层序即镜面反转 | [`pta/L2-011-mirror-tree`](pta/L2-011-mirror-tree) |
| L2-013 红色警报 | 连通性 | 每删一点重算连通块，数量增加才报警 | [`pta/L2-013-red-alert`](pta/L2-013-red-alert) |
| L2-018 多项式A除以B | 多项式长除 | map 存项，显式删最高次防浮点残差 | [`pta/L2-018-poly-division`](pta/L2-018-poly-division) |
| L2-023 图着色问题 | 图 / 哈希 | 不同颜色数恰为 K 且每条边两端异色 | [`pta/L2-023-graph-coloring`](pta/L2-023-graph-coloring) |
| L2-025 分而治之 | 图 / 标记 | 剩余城市之间不存在任何边 | [`pta/L2-025-divide-conquer`](pta/L2-025-divide-conquer) |
| L2-027 名人堂与代金券 | 排序 / 并列名次 | 成绩降序账号升序；名次 = 1 + 严格更高人数 | [`pta/L2-027-hall-of-fame`](pta/L2-027-hall-of-fame) |
| L2-030 冰岛人 | 哈希 / 祖先判定 | 后缀判性别与父名，倍增判五代内共同祖先 | [`pta/L2-030-icelandic-names`](pta/L2-030-icelandic-names) |
| L2-032 彩虹瓶 | 栈 / 模拟 | 栈顶连续匹配装填，注意容量上限 | [`pta/L2-032-rainbow-bottle`](pta/L2-032-rainbow-bottle) |
| L2-036 网红点打卡攻略 | 模拟 | 邻接矩阵检查"走遍每点一次"的打卡序列 | [`pta/L2-036-influencer-checkin`](pta/L2-036-influencer-checkin) |
| L2-038 病毒溯源 | 树 / DFS | 逆后序求高度，最大高度孩子中取编号最小 | [`pta/L2-038-virus-chain`](pta/L2-038-virus-chain) |
| L2-043 龙龙送外卖 | 树 / LCA | 并集子树边数 E、最深 D，答案 2E − D | [`pta/L2-043-dragon-delivery`](pta/L2-043-dragon-delivery) |
| L2-044 大众情人 | Floyd | 取"异性到本人最大距离"最小的人 | [`pta/L2-044-popular-lover`](pta/L2-044-popular-lover) |
| L3-002 特殊堆栈 | 栈 / 树状数组 | BIT 上二分第 (size+1)/2 小 | [`pta/L3-002-special-stack`](pta/L3-002-special-stack) |
| L3-003 社交集群 | 并查集 | 同一兴趣的首现者与人合并 | [`pta/L3-003-social-cluster`](pta/L3-003-social-cluster) |
| L3-004 肿瘤诊断 | 三维 BFS | 六连通洪水填充，体积 ≥ T 累加 | [`pta/L3-004-tumor`](pta/L3-004-tumor) |
| L3-005 垃圾箱分布 | Dijkstra | 每个候选跑最短路，按最小距离/平均距离选优 | [`pta/L3-005-trash-bin`](pta/L3-005-trash-bin) |
| L3-007 天梯地图 | 双关键字最短路 | (时间,长度)/(长度,边数) 字典序 Dijkstra | [`pta/L3-007-ladder-map`](pta/L3-007-ladder-map) |
| L3-008 喊山 | BFS | 最远距离的节点中取编号最小 | [`pta/L3-008-mountain-shout`](pta/L3-008-mountain-shout) |
| L3-009 长城 | 计算几何 / 上凸壳 | 上凸壳顶点数 − 1，叉积用 __int128 | [`pta/L3-009-great-wall`](pta/L3-009-great-wall) |
| L3-015 球队食物链 | 状压 DP | 固定起点 1，g[mask][last] 可达性 + 逐位贪心 | [`pta/L3-015-team-food-chain`](pta/L3-015-team-food-chain) |
| L3-017 森森快递 | 贪心 / 线段树 | 右端点排序，区间取 min 后区间减 | [`pta/L3-017-sensen-express`](pta/L3-017-sensen-express) |
| L3-020 至多删三个字符 | DP / 去重 | f[i][j] 删 j 个的本质不同串，按上次出现去重 | [`pta/L3-020-delete-three`](pta/L3-020-delete-three) |
| L2-007 家庭房产 | 并查集 | 合并亲属，按根汇总人口、房产和面积 | [`pta/L2-007-family-property`](pta/L2-007-family-property) |
| L2-010 排座位 | 并查集 | 朋友传递用并查集，敌对关系单独存 | [`pta/L2-010-seating-arrangement`](pta/L2-010-seating-arrangement) |
| L2-012 关于堆的判断 | 小顶堆 | 插入建堆，利用完全二叉树下标关系判断 | [`pta/L2-012-heap-judgment`](pta/L2-012-heap-judgment) |
| L2-014 列车调度 | 贪心 / 集合 | 放到尾部大于 x 且最小的铁轨，等价 LIS 长度 | [`pta/L2-014-train-dispatch`](pta/L2-014-train-dispatch) |
| L2-015 互评成绩 | 排序 / 模拟 | 去最高最低取平均，取前 M 再升序输出 | [`pta/L2-015-peer-evaluation`](pta/L2-015-peer-evaluation) |
| L2-019 悄悄关注 | 哈希 / 排序 | 点赞数交叉相乘与平均值比较，排除关注列表 | [`pta/L2-019-secret-follow`](pta/L2-019-secret-follow) |
| L2-020 功夫传人 | 树 / BFS | 逐代乘折扣，叶子再乘得道倍数 | [`pta/L2-020-kung-fu-successor`](pta/L2-020-kung-fu-successor) |
| L2-022 重排链表 | 链表 / 数组模拟 | 按 next 收集结点，首尾交替重连 | [`pta/L2-022-rearrange-linked-list`](pta/L2-022-rearrange-linked-list) |
| L2-024 部落 | 并查集 | 圈内合并，统计出现人数和根数量 | [`pta/L2-024-tribe`](pta/L2-024-tribe) |
| L2-026 小字辈 | 树 / BFS | 从老祖宗 BFS，取最大层并升序输出 | [`pta/L2-026-junior`](pta/L2-026-junior) |
| L2-031 深入虎穴 | 树 / BFS | 入度为 0 的是入口，BFS 找最远门 | [`pta/L2-031-deep-tiger-den`](pta/L2-031-deep-tiger-den) |
| L2-033 简单计算器 | 栈 / 模拟 | 双栈按 `n2 op n1` 计算，注意除零 | [`pta/L2-033-stack-calculator`](pta/L2-033-stack-calculator) |
| L2-037 包装机 | 模拟 / 栈 | 轨道指针 + 筐栈，满筐先强制出栈 | [`pta/L2-037-packaging-machine`](pta/L2-037-packaging-machine) |
| L2-039 清点代码库 | 哈希 / 排序 | 序列分组计数，次数降序、序列升序 | [`pta/L2-039-duplicate-modules`](pta/L2-039-duplicate-modules) |
| L2-040 哲哲打游戏 | 模拟 | 邻接表 + 100 个存档位直接模拟 | [`pta/L2-040-zhezhe-game`](pta/L2-040-zhezhe-game) |
| L2-041 插松枝 | 模拟 / 栈 | 盒子栈 + 推送器指针，按三条件换枝 | [`pta/L2-041-pine-branches`](pta/L2-041-pine-branches) |
| L2-047 锦标赛 | 完全二叉树 / 构造 | 败者最大值约束，自顶向下分配胜者 | [`pta/L2-047-tournament`](pta/L2-047-tournament) |
| L2-052 吉利矩阵 | DFS / 回溯 | 枚举前 N-1 行，最后一行由列和唯一确定 | [`pta/L2-052-lucky-matrix`](pta/L2-052-lucky-matrix) |
| L2-054 三点共线 | 枚举 / 哈希 | 三层各取一点，`a+c=2b`，枚举最小的两层 | [`pta/L2-054-three-collinear`](pta/L2-054-three-collinear) |
| 折纸打孔（三次折叠） | 几何变换 | 反向展开三次折叠，收集原坐标去重 | [`pta/paper-folding-punch`](pta/paper-folding-punch) |
| L1-107 高温补贴 | 条件判断 | T≥35 且 t≥33 分露天/室内，否则不热/舒适 | [`pta/L1-107-heat-subsidy`](pta/L1-107-heat-subsidy) |
| L1-108 零头就抹了吧 | 位运算 / 枚举 | 不超过 N 的最大 2 的幂 | [`pta/L1-108-round-off`](pta/L1-108-round-off) |
| L1-109 这是字符串题 | 字符串 / 计数 | 统计 26 字母频次并加权求和 | [`pta/L1-109-string-problem`](pta/L1-109-string-problem) |
| L1-110 这不是字符串题 | 模拟 / KMP | 查找替换 + 插入平均数 + 区间翻转 | [`pta/L1-110-not-string-problem`](pta/L1-110-not-string-problem) |
| L1-111 大幂数 | 枚举 / 幂和 | 从大幂次枚举连续幂和是否为 n | [`pta/L1-111-big-power-sum`](pta/L1-111-big-power-sum) |
| L1-113 一行代码 | 输出 | 直接输出指定句子 | [`pta/L1-113-one-line-code`](pta/L1-113-one-line-code) |
| L1-114 要刷多少题 | 简单计算 | 年数 × 15 | [`pta/L1-114-how-many-problems`](pta/L1-114-how-many-problems) |
| L1-115 就挺突然的 | 条件判断 | 寿命 = B−A，按上下限分类 | [`pta/L1-115-sudden-lifespan`](pta/L1-115-sudden-lifespan) |
| L1-117 做什么都被骂怎么办 | 标记 / 排序 | 输出从未被夸过（记录全为被骂）的编号 | [`pta/L1-117-do-nothing`](pta/L1-117-do-nothing) |
| L1-118 钓鱼佬专用挪车电话 | 字符串 / 计数 | 每行 m 的个数即一位数字 | [`pta/L1-118-fishing-phone`](pta/L1-118-fishing-phone) |
| L1-119 网络流量监测 | 统计 / 排序 | 最值、均值，标出超 2.9 倍均值的点 | [`pta/L1-119-network-traffic`](pta/L1-119-network-traffic) |
| L2-003 月饼 | 贪心 / 分数背包 | 按单价降序取库存 | [`pta/L2-003-mooncake`](pta/L2-003-mooncake) |
| L2-004 这是二叉搜索树吗？ | 二叉树 / 递归 | 前序校验 BST/镜像并输出后序 | [`pta/L2-004-is-bst`](pta/L2-004-is-bst) |

### PAT / 其他

| 题目 | 考点 | 一句话思路 | 目录 |
| --- | --- | --- | --- |
| PAT Top 1001 Battle Over Cities - Hard Version | 最小生成树 | 枚举被攻占城市，Kruskal 求剩余图最小修复代价 | [`pat/1001-battle-over-cities-hard`](pat/1001-battle-over-cities-hard) |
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
| 寻宝图（岛屿统计） | 网格 BFS | 连通块计数并标记是否含宝藏格 | [`misc/treasure-map`](misc/treasure-map) |
| 蛇语 | 字符串 / 哈希 | 按每字拼音首字母签名分组，组内字典序 | [`misc/snake-language`](misc/snake-language) |
| 鱼与熊掌 | 倒排索引 | 物品→拥有者列表，时间戳标记求交集 | [`misc/fish-and-paw`](misc/fish-and-paw) |
| 点赞狂魔 | 哈希 / 排序 | 不同标签数降序，出现均值升序 | [`misc/like-maniac`](misc/like-maniac) |
| 括号拆解 | 表达式解析 | 递归下降 + 后序输出每步操作 | [`misc/bracket-breakdown`](misc/bracket-breakdown) |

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
