# cp-solutions

个人算法题解集，95 题，按题集归类：

* **团体程序设计天梯赛 · 练习集**（`pta/`，86 题）
* **PAT (Top Level) Practice**（`pat-top/`，7 题）
* **未编号 / 自选题**（`misc/`，2 题）

每题一个目录，内容固定为 **题面 → 题意 → 思路 → 实现要点 → 验证 → 文件**，
附带可编译代码、官方样例、必要的暴力/对拍程序和随机数据生成器。
代码以 C++17 为主（个别题目另附 C / Rust 对照实现），在本机 GCC 16.2
（MinGW-w64）下以 `-O2` 编译。

## 题目索引

### 一、团体程序设计天梯赛 · 练习集

题集 ID `994805046380707840`。

| 题目 | 考点 | 一句话思路 | 目录 |
| --- | --- | --- | --- |
| L1-107 高温补贴 | 条件判断 | T≥35 且 t≥33 分露天/室内，否则不热/舒适 | [`pta/L1-107-heat-subsidy`](pta/L1-107-heat-subsidy) |
| L1-108 零头就抹了吧 | 位运算 / 枚举 | 不超过 N 的最大 2 的幂 | [`pta/L1-108-round-off`](pta/L1-108-round-off) |
| L1-109 这是字符串题 | 字符串 / 计数 | 统计 26 字母频次并加权求和 | [`pta/L1-109-string-problem`](pta/L1-109-string-problem) |
| L1-110 这不是字符串题 | 模拟 / KMP | 查找替换 + 插入平均数 + 区间翻转 | [`pta/L1-110-not-string-problem`](pta/L1-110-not-string-problem) |
| L1-111 大幂数 | 枚举 / 幂和 | 从大幂次枚举连续幂和是否为 n | [`pta/L1-111-big-power-sum`](pta/L1-111-big-power-sum) |
| L1-113 一行代码 | 输出 | 直接输出指定句子 | [`pta/L1-113-one-line-code`](pta/L1-113-one-line-code) |
| L1-114 要刷多少题 | 简单计算 | 年数 × 15 | [`pta/L1-114-how-many-problems`](pta/L1-114-how-many-problems) |
| L1-115 就挺突然的 | 条件判断 | 寿命 = B−A，按上下限分类 | [`pta/L1-115-sudden-lifespan`](pta/L1-115-sudden-lifespan) |
| L1-116 普及赛排名 | 简单计数 | 统计评级分 < 1700 的人数 | [`pta/L1-116-pujisai-rank`](pta/L1-116-pujisai-rank) |
| L1-117 做什么都被骂怎么办 | 标记 / 排序 | 输出从未被夸过（记录全为被骂）的编号 | [`pta/L1-117-do-nothing`](pta/L1-117-do-nothing) |
| L1-118 钓鱼佬专用挪车电话 | 字符串 / 计数 | 每行 m 的个数即一位数字 | [`pta/L1-118-fishing-phone`](pta/L1-118-fishing-phone) |
| L1-119 网络流量监测 | 统计 / 排序 | 最值、均值，标出超 2.9 倍均值的点 | [`pta/L1-119-network-traffic`](pta/L1-119-network-traffic) |
| L1-120 智慧文本编辑器 | 字符串模拟 | 查找前 3 次 / 整串插入 / 区间翻转 | [`pta/L1-120-smart-editor`](pta/L1-120-smart-editor) |
| L2-003 月饼 | 贪心 / 分数背包 | 按单价降序取库存 | [`pta/L2-003-mooncake`](pta/L2-003-mooncake) |
| L2-004 这是二叉搜索树吗？ | 二叉树 / 递归 | 前序校验 BST/镜像并输出后序 | [`pta/L2-004-is-bst`](pta/L2-004-is-bst) |
| L2-007 家庭房产 | 并查集、家庭统计、排序 | 合并亲属，按根汇总人口、房产和面积 | [`pta/L2-007-family-property`](pta/L2-007-family-property) |
| L2-008 最长对称子串 | 字符串、中心扩展 | 枚举奇偶中心向两侧扩展 | [`pta/L2-008-longest-symmetric`](pta/L2-008-longest-symmetric) |
| L2-009 抢红包 | 模拟、排序 | 净收入排序；整数拆出元与分避免浮点误差 | [`pta/L2-009-red-envelope`](pta/L2-009-red-envelope) |
| L2-010 排座位 | 并查集、敌对关系、查询 | 朋友传递用并查集，敌对关系单独存 | [`pta/L2-010-seating-arrangement`](pta/L2-010-seating-arrangement) |
| L2-011 玩转二叉树 | 二叉树重建、层序遍历 | 中序 + 前序重建，先右后左层序即镜面反转 | [`pta/L2-011-mirror-tree`](pta/L2-011-mirror-tree) |
| L2-012 关于堆的判断 | 小顶堆、完全二叉树、字符串解析 | 插入建堆，利用完全二叉树下标关系判断 | [`pta/L2-012-heap-judgment`](pta/L2-012-heap-judgment) |
| L2-013 红色警报 | 图的连通性、并查集 / DFS | 每删一点重算连通块，数量增加才报警 | [`pta/L2-013-red-alert`](pta/L2-013-red-alert) |
| L2-014 列车调度 | 贪心、集合、最长上升子序列 | 放到尾部大于 x 且最小的铁轨，等价 LIS 长度 | [`pta/L2-014-train-dispatch`](pta/L2-014-train-dispatch) |
| L2-015 互评成绩 | 排序、模拟 | 去最高最低取平均，取前 M 再升序输出 | [`pta/L2-015-peer-evaluation`](pta/L2-015-peer-evaluation) |
| L2-018 多项式A除以B | 多项式长除法、浮点输出 | map 存项，显式删最高次防浮点残差 | [`pta/L2-018-poly-division`](pta/L2-018-poly-division) |
| L2-019 悄悄关注 | 哈希表、排序、平均值 | 点赞数交叉相乘与平均值比较，排除关注列表 | [`pta/L2-019-secret-follow`](pta/L2-019-secret-follow) |
| L2-020 功夫传人 | 树、BFS、浮点数 | 逐代乘折扣，叶子再乘得道倍数 | [`pta/L2-020-kung-fu-successor`](pta/L2-020-kung-fu-successor) |
| L2-021 点赞狂魔 | 哈希去重、排序 | 不同标签数降序，出现均值升序 | [`pta/L2-021-like-maniac`](pta/L2-021-like-maniac) |
| L2-022 重排链表 | 链表、数组模拟 | 按 next 收集结点，首尾交替重连 | [`pta/L2-022-rearrange-linked-list`](pta/L2-022-rearrange-linked-list) |
| L2-023 图着色问题 | 图、哈希判重 | 不同颜色数恰为 K 且每条边两端异色 | [`pta/L2-023-graph-coloring`](pta/L2-023-graph-coloring) |
| L2-024 部落 | 并查集、连通块计数 | 圈内合并，统计出现人数和根数量 | [`pta/L2-024-tribe`](pta/L2-024-tribe) |
| L2-025 分而治之 | 图、标记 | 剩余城市之间不存在任何边 | [`pta/L2-025-divide-conquer`](pta/L2-025-divide-conquer) |
| L2-026 小字辈 | 树、BFS、层级统计 | 从老祖宗 BFS，取最大层并升序输出 | [`pta/L2-026-junior`](pta/L2-026-junior) |
| L2-027 名人堂与代金券 | 排序、并列名次 | 成绩降序账号升序；名次 = 1 + 严格更高人数 | [`pta/L2-027-hall-of-fame`](pta/L2-027-hall-of-fame) |
| L2-030 冰岛人 | 哈希、父子关系、倍增/祖先判定 | 后缀判性别与父名，倍增判五代内共同祖先 | [`pta/L2-030-icelandic-names`](pta/L2-030-icelandic-names) |
| L2-031 深入虎穴 | 树、BFS、入度 | 入度为 0 的是入口，BFS 找最远门 | [`pta/L2-031-deep-tiger-den`](pta/L2-031-deep-tiger-den) |
| L2-032 彩虹瓶 | 栈、模拟 | 栈顶连续匹配装填，注意容量上限 | [`pta/L2-032-rainbow-bottle`](pta/L2-032-rainbow-bottle) |
| L2-033 简单计算器 | 栈、模拟、整数除法 | 双栈按 `n2 op n1` 计算，注意除零 | [`pta/L2-033-stack-calculator`](pta/L2-033-stack-calculator) |
| L2-036 网红点打卡攻略 | 模拟、邻接矩阵 | 邻接矩阵检查"走遍每点一次"的打卡序列 | [`pta/L2-036-influencer-checkin`](pta/L2-036-influencer-checkin) |
| L2-037 包装机 | 模拟、栈、队列 | 轨道指针 + 筐栈，满筐先强制出栈 | [`pta/L2-037-packaging-machine`](pta/L2-037-packaging-machine) |
| L2-038 病毒溯源 | 树、DFS、贪心构造最小序列 | 逆后序求高度，最大高度孩子中取编号最小 | [`pta/L2-038-virus-chain`](pta/L2-038-virus-chain) |
| L2-039 清点代码库 | 哈希表、排序、序列分组 | 序列分组计数，次数降序、序列升序 | [`pta/L2-039-duplicate-modules`](pta/L2-039-duplicate-modules) |
| L2-040 哲哲打游戏 | 模拟、邻接表、存档 | 邻接表 + 100 个存档位直接模拟 | [`pta/L2-040-zhezhe-game`](pta/L2-040-zhezhe-game) |
| L2-041 插松枝 | 模拟、栈、队列 | 盒子栈 + 推送器指针，按三条件换枝 | [`pta/L2-041-pine-branches`](pta/L2-041-pine-branches) |
| L2-043 龙龙送外卖 | 树、LCA 思想、维护并集子树 | 并集子树边数 E、最深 D，答案 2E − D | [`pta/L2-043-dragon-delivery`](pta/L2-043-dragon-delivery) |
| L2-044 大众情人 | Floyd 多源最短路 | 取"异性到本人最大距离"最小的人 | [`pta/L2-044-popular-lover`](pta/L2-044-popular-lover) |
| L2-047 锦标赛 | 完全二叉树、构造、贪心 | 败者最大值约束，自顶向下分配胜者 | [`pta/L2-047-tournament`](pta/L2-047-tournament) |
| L2-048 寻宝图（岛屿统计） | 网格连通块、BFS | 连通块计数并标记是否含宝藏格 | [`pta/L2-048-treasure-map`](pta/L2-048-treasure-map) |
| L2-049 鱼与熊掌 | 倒排索引、标记数组 | 物品→拥有者列表，时间戳标记求交集 | [`pta/L2-049-fish-and-paw`](pta/L2-049-fish-and-paw) |
| L2-050 蛇语（自动翻译） | 字符串、哈希表 | 按每字拼音首字母签名分组，组内字典序 | [`pta/L2-050-snake-language`](pta/L2-050-snake-language) |
| L2-052 吉利矩阵 | DFS、回溯、组合枚举 | 枚举前 N-1 行，最后一行由列和唯一确定 | [`pta/L2-052-lucky-matrix`](pta/L2-052-lucky-matrix) |
| L2-053 括号拆解（按执行顺序列出操作） | 表达式解析、后序遍历 | 递归下降 + 后序输出每步操作 | [`pta/L2-053-bracket-breakdown`](pta/L2-053-bracket-breakdown) |
| L2-054 三点共线 | 枚举、哈希、排序 | 三层各取一点，`a+c=2b`，枚举最小的两层 | [`pta/L2-054-three-collinear`](pta/L2-054-three-collinear) |
| L3-002 特殊堆栈 | 栈、树状数组求第 k 小 | BIT 上二分第 (size+1)/2 小 | [`pta/L3-002-special-stack`](pta/L3-002-special-stack) |
| L3-003 社交集群 | 并查集 | 同一兴趣的首现者与人合并 | [`pta/L3-003-social-cluster`](pta/L3-003-social-cluster) |
| L3-004 肿瘤诊断 | 三维 BFS / 洪水填充 | 六连通洪水填充，体积 ≥ T 累加 | [`pta/L3-004-tumor`](pta/L3-004-tumor) |
| L3-005 垃圾箱分布 | 最短路（Dijkstra）、多关键字比较 | 每个候选跑最短路，按最小距离/平均距离选优 | [`pta/L3-005-trash-bin`](pta/L3-005-trash-bin) |
| L3-007 天梯地图 | 带双关键字的最短路、路径还原 | (时间,长度)/(长度,边数) 字典序 Dijkstra | [`pta/L3-007-ladder-map`](pta/L3-007-ladder-map) |
| L3-008 喊山 | BFS | 最远距离的节点中取编号最小 | [`pta/L3-008-mountain-shout`](pta/L3-008-mountain-shout) |
| L3-009 长城 | 计算几何、上凸壳、单调栈 | 上凸壳顶点数 − 1，叉积用 __int128 | [`pta/L3-009-great-wall`](pta/L3-009-great-wall) |
| L3-010 是否完全二叉搜索树 | 二叉搜索树、完全二叉树、层序遍历 | 堆式编号，最大下标等于 N | [`pta/L3-010-complete-bst`](pta/L3-010-complete-bst) |
| L3-011 直捣黄龙 | 最短路、Dijkstra、路径计数、路径还原 | 距离、城镇数、歼敌数三关键字 + 路径计数 | [`pta/L3-011-battle-through`](pta/L3-011-battle-through) |
| L3-012 水果忍者 | 计算几何、斜率区间、分数比较 | 枚举下端点，维护斜率区间，分数精确比较 | [`pta/L3-012-fruit-ninja`](pta/L3-012-fruit-ninja) |
| L3-013 非常弹的球 | 物理推导、等比数列 | 45° 最远，总距离为等比级数 | [`pta/L3-013-bouncy-ball`](pta/L3-013-bouncy-ball) |
| L3-014 周游世界 | 最短路、状态图、路径还原 | 线路出现位置建图，乘车 `(1,0)`、换乘 `(0,1)` | [`pta/L3-014-around-the-world`](pta/L3-014-around-the-world) |
| L3-015 球队“食物链” | 状压 DP、哈密顿回路、贪心构造 | 固定起点 1，g[mask][last] 可达性 + 逐位贪心 | [`pta/L3-015-team-food-chain`](pta/L3-015-team-food-chain) |
| L3-016 二叉搜索树的结构 | 二叉搜索树、字符串解析、父子关系 | 值映射结点，按父子关系判断六类陈述 | [`pta/L3-016-bst-structure`](pta/L3-016-bst-structure) |
| L3-017 森森快递 | 贪心、线段树（区间取 min / 区间加） | 右端点排序，区间取 min 后区间减 | [`pta/L3-017-sensen-express`](pta/L3-017-sensen-express) |
| L3-018 森森美图 | 网格图、Dijkstra、计算几何、八连通 | 叉积分半平面，两侧各跑一次最短路 | [`pta/L3-018-sensensen-photo`](pta/L3-018-sensensen-photo) |
| L3-019 代码排版 | 字符串处理、递归下降、代码格式化 | 解析控制结构，普通语句读到分号换行 | [`pta/L3-019-code-formatting`](pta/L3-019-code-formatting) |
| L3-020 至多删三个字符 | 动态规划、去重（本质不同子序列） | f[i][j] 删 j 个的本质不同串，按上次出现去重 | [`pta/L3-020-delete-three`](pta/L3-020-delete-three) |
| L3-021 神坛 · 最小面积三角形 | 计算几何、极角排序、旋转扫描、精度 | 枚举极点 + 极角排序；另有严格正确的旋转扫描版 | [`pta/L3-021-min-area-triangle`](pta/L3-021-min-area-triangle) |
| L3-022 地铁一日游 | Floyd 全源最短路、图的传递闭包、题意细节 | Floyd + 每个点的可下车集合 + bitset 传递闭包 | [`pta/L3-022-metro-tour`](pta/L3-022-metro-tour) |
| L3-024 Oriol和David | 启发式搜索 / 双人路径规划 / 局部搜索 | 随机重启 + 2-opt\\* 后缀交换 + ILS，最小化双人 makespan | [`pta/L3-024-oriol-david`](pta/L3-024-oriol-david) |
| L3-026 传送门 · 动态维护 Σ x·f(x) | 置换的环分解、动态序列维护、带翻转 Treap | 半边节点拆环 + 带翻转 Treap 维护相邻乘积 | [`pta/L3-026-portal`](pta/L3-026-portal) |
| L3-027 可怜的复杂度 | 期望的线性性、容斥、本质不同子串、状态压缩 DP | 子串容斥 + 划分 DP；优化版复用状态自动机 + 前缀和 | [`pta/L3-027-poor-complexity`](pta/L3-027-poor-complexity) |
| L3-029 还原文件 | 字符串匹配、滚动哈希、DFS 回溯 | 双模哈希匹配断口子串，回溯拼接；相邻纸条共享一个角点 | [`pta/L3-029-restore-file`](pta/L3-029-restore-file) |
| L3-032 所有 DFS 序的逆序对之和 | 组合计数、Euler 序、树状数组 | 答案 = P·(A + B/2)，A 用 Euler 序 + BIT | [`pta/L3-032-dfs-order-inversions`](pta/L3-032-dfs-order-inversions) |
| L3-033 教科书般的亵渎 | 概率转化、状压 DP、剪枝、组合计数 | 转化为"剩余血量恰为 1..M" + 掩码 DP + 贪心剪枝 | [`pta/L3-033-xiedu`](pta/L3-033-xiedu) |
| L3-034 超能力者大赛 | 按题意模拟、Floyd 字典序最短路、分桶检索 | 按题意逐日模拟，(时间, 边数) 字典序 Floyd | [`pta/L3-034-superpower`](pta/L3-034-superpower) |
| L3-035 完美树 | 树形 DP、贪心选择、线性选择（nth_element） | 子树黑点数只能是 ⌊s/2⌋/⌈s/2⌉，取 delta 最小的孩子 | [`pta/L3-035-perfect-tree`](pta/L3-035-perfect-tree) |
| L3-036 血染钟楼 | 问题转化、二维偏序计数、线段树 / 吉司机线段树 | 并集签名唯一 ⇔ 二维偏序，吉司机线段树 + BIT | [`pta/L3-036-blood-clocktower`](pta/L3-036-blood-clocktower) |
| L3-037 夺宝大赛 | 多源最短路、按时间分桶、常数优化 | 大本营反向 BFS + 按时间分桶，同刻 ≥2 支全灭 | [`pta/L3-037-duobao-dasai`](pta/L3-037-duobao-dasai) |
| L3-039 攀岩 | 计算几何（三点最小覆盖圆）、最小瓶颈路、剪枝 | 三点最小覆盖圆 + min-max Dijkstra + MST 下界剪枝 | [`pta/L3-039-climbing`](pta/L3-039-climbing) |
| L3-040 人生就像一场旅行 | 全源最短路、双关键字 DP、剪枝 | Floyd 维护 (最小旅费, 最大心情) 双关键字 | [`pta/L3-040-travel`](pta/L3-040-travel) |
| L3-042 污染大亨 | 树、状压 DP、同构子树压缩、记忆化搜索 | 反向枚举 + 同构子树压缩，按状态缓存整条天数向量 | [`pta/L3-042-pollution-tycoon`](pta/L3-042-pollution-tycoon) |

### 二、PAT (Top Level) Practice

题集 ID `994805148990160896`，均为 35 分、英文题面。

| 题目 | 考点 | 一句话思路 | 目录 |
| --- | --- | --- | --- |
| 1001 Battle Over Cities - Hard Version | 最小生成树、Kruskal、枚举 | 枚举被攻占城市，Kruskal 求剩余图最小修复代价 | [`pat-top/1001-battle-over-cities-hard`](pat-top/1001-battle-over-cities-hard) |
| 1007 Red-black Tree · 红黑树计数 | 树形 DP、黑高分层、卷积 | 按黑高分层，左右子树卷积 | [`pat-top/1007-red-black-tree`](pat-top/1007-red-black-tree) |
| 1008 Airline Routes · 航线往返查询 | 强连通分量、Tarjan、迭代写法 | A↔B 可行 ⇔ 同一 SCC，迭代 Tarjan | [`pat-top/1008-airline-routes`](pat-top/1008-airline-routes) |
| 1009 Triple Inversions · 三元逆序对 | 树状数组、前后缀统计 | 枚举中间元素，Σ 左大 × 右小 | [`pat-top/1009-triple-inversions`](pat-top/1009-triple-inversions) |
| 1010 Lehmer Code · Lehmer 码 | 树状数组、离散化 | 从右往左扫，查询名次前缀和 | [`pat-top/1010-lehmer-code`](pat-top/1010-lehmer-code) |
| 1011 Cut Rectangles · 切矩形 | 多边形凸性判定、旋转/翻转枚举、拼接合法性 | 枚举 8 种变换 × 贴合边，判定轴对齐矩形 | [`pat-top/1011-cut-rectangles`](pat-top/1011-cut-rectangles) |
| 1013 Image Segmentation · 图像分割 | 最小生成树、Kruskal、并查集 | Kruskal + `w ≤ min(H(Cu), H(Cv))` 判据 | [`pat-top/1013-image-segmentation`](pat-top/1013-image-segmentation) |

### 三、未编号 / 自选题

组内两道题不属于上述题集（或题面未标注编号），单独存放。

| 题目 | 考点 | 一句话思路 | 目录 |
| --- | --- | --- | --- |
| 国际关系模型：切比雪夫距离总代价 | 距离和公式化 / 闭式求和 | 正方形层计数 + min 多项式求和，O(nm) | [`misc/influence-chebyshev-distance`](misc/influence-chebyshev-distance) |
| 折纸打孔（三次折叠） | 几何变换、逆映射、去重 | 反向展开三次折叠，收集原坐标去重 | [`misc/paper-folding-punch`](misc/paper-folding-punch) |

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

README 固定六节：

1. **题面** —— 官方原文（描述 / 输入 / 输出 / 样例 / 数据范围），英文题保留英文；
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

个别题目需要 C++17 的结构化绑定；L3-021 的两个版本分别对应"PTA 数据可 AC"和
"严格正确"；L3-027 另附 C / Rust 对照实现，编译方式见该题目录。

## 说明

* 题目版权归 PTA / PAT 及各题出题人所有。README 的「题面」一节摘录官方原文，
  只为离线复习方便；「题意」一节按实现整理，是压缩重述，两节互为对照。
  「题面」正文与 `official*` 样例取自 PTA 题目页（题集 `994805046380707840` /
  `994805148990160896`），原样保留，只清理了站方插入的隐形水印字符。
* `official*` 是官方数据，`sample*` 是自测数据（答案可能只覆盖部分情况）。
  早期 18 题的官方样例已用本仓库代码实跑逐字比对；其余题目本轮只做了原样收录，
  未逐一重跑，各题「验证」一节的结论以该节写明的为准。
* 已验证的结论（对拍组数、实测耗时）写在各题「验证」一节；未验证的地方会明确写"仅自测"。
* 仓库只收题目相关的内容：源码、样例、暴力与生成器。可执行文件、编译中间产物和
  大体量随机测试数据不入库。

## License

[MIT](LICENSE)
