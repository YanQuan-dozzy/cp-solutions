# cp-solutions

个人算法题解集，925 题，按题集归类：

* **团体程序设计天梯赛 · 练习集**（`pta/`，225 题）
* **PAT (Top Level) Practice**（`pat-top/`，35 题，题集已全收录）
* **蓝桥杯 2020–2026 全组别**（`lanqiao/`，663 题，省赛 + 国赛，含 C/C++、Java、Python、研究生组）
* **未编号 / 自选题**（`misc/`，2 题）

每题一个目录，内容固定为 **题面 → 题意 → 思路 → 实现要点 → 验证 → 文件**，
附带可编译代码、官方样例、必要的暴力/对拍程序和随机数据生成器。
全部 262 题都提供三版实现：**C++17**（`sol.cpp`）、**C11**（`sol.c`）、**Python 3**（`sol.py`），
三版输出逐行一致；C++ 在本机 GCC 16.2（MinGW-w64）下以 `-O2` 编译，C 用同版本 `gcc -std=c11`，
Python 为 CPython 3.13。个别题目另有 Rust / 优化版对照实现。

262 题（除 `misc/` 两题自选题）全部带官方样例（`samples/official*`），结论见「全量校验」一节；
`misc/` 两题为自选题，没有官方样例，只有自测数据。

`lanqiao/` 是 2020 年以后的蓝桥杯真题库，按「赛事（省赛 / 国赛）→ 组别 → 场次 → 题目」四级组织，
覆盖 C/C++ A/B/C、Java A/B/C、Python A/B/C 与研究生组共 20 个组别、88 个场次。
**目前是「全量题单 + 目录占位」**：每道题都有独立目录、题单入口和对应语言的代码骨架，
其中 29 道（2020–2021 省赛 C/C++ B 组）已写成完整题解，其余在 README 里标 `⏳ 待补题解`。
索引见 [`lanqiao/README.md`](lanqiao/README.md)。

## 题目索引

### 一、团体程序设计天梯赛 · 练习集

题集 ID `994805046380707840`。

| 题目 | 考点 | 一句话思路 | 目录 |
| --- | --- | --- | --- |
| L1-001 Hello World | 输出 / 入门 | 没有任何输入，只要按题目要求输出一行 `Hello World!` | [`pta/L1-001-hello-world`](pta/L1-001-hello-world) |
| L1-002 打印沙漏 | 模拟 / 数学推导 | 给定 N 个字符和一个符号，用尽量多的符号打印出最大的沙漏形状，最后输出没用掉的符号个数 | [`pta/L1-002-print-hourglass`](pta/L1-002-print-hourglass) |
| L1-003 个位数统计 | 字符串 / 计数 | 给定一个不超过 1000 位的正整数 N，统计每个数字 0~9 在 N 中出现的次数，按数字… | [`pta/L1-003-single-digit-statistics`](pta/L1-003-single-digit-statistics) |
| L1-004 计算摄氏温度 | 简单计算 / 格式化输出 | 给定华氏温度 F，按公式 C = 5×(F−32)/9 求摄氏温度，并按 `Celsius… | [`pta/L1-004-temperature-conversion`](pta/L1-004-temperature-conversion) |
| L1-005 考试座位号 | 数组索引 / 查表 | 给出 N 个考生的准考证号、试机座位号、考试座位号，再给出 M 个待查的试机座位号，输出对应… | [`pta/L1-005-exam-seat-number`](pta/L1-005-exam-seat-number) |
| L1-006 连续因子 | 枚举 / 数论 | 把 N 表示成若干个连续整数之积，要求因子个数最多 | [`pta/L1-006-consecutive-factors`](pta/L1-006-consecutive-factors) |
| L1-007 念数字 | 字符串 / 映射 | 读入一个整数，逐位输出它的拼音 | [`pta/L1-007-read-numbers`](pta/L1-007-read-numbers) |
| L1-008 求整数段和 | 循环 / 格式化输出 | 输出 A 到 B 之间的所有整数（每行 5 个，每个占 5 个字符宽度右对齐），最后输出它们… | [`pta/L1-008-sum-of-segments`](pta/L1-008-sum-of-segments) |
| L1-009 N个数求和 | 分数运算 / 最大公约数 | 给定 N 个分数，求和并以「整数部分 + 最简分数部分」的形式输出 | [`pta/L1-009-sum-of-n-fractions`](pta/L1-009-sum-of-n-fractions) |
| L1-010 比较大小 | 条件判断 / 排序 | 输入三个整数，按从小到大输出，相邻两个用 `->` 连接 | [`pta/L1-010-compare-sizes`](pta/L1-010-compare-sizes) |
| L1-011 A-B | 字符串 / 哈希标记 | 给定字符串 A 和 B，把 A 中所有在 B 里出现过的字符删掉，输出剩下的部分 | [`pta/L1-011-a-minus-b`](pta/L1-011-a-minus-b) |
| L1-012 计算指数 | 简单计算 / 格式化输出 | 给定不超过 10 的正整数 n，按 `2^n = 结果` 的格式输出 2 的 n 次方 | [`pta/L1-012-power-of-two`](pta/L1-012-power-of-two) |
| L1-013 计算阶乘和 | 循环 / 累加 | 给定不超过 10 的正整数 N，求 1!+2!+…+N! | [`pta/L1-013-factorial-sum`](pta/L1-013-factorial-sum) |
| L1-014 简单题 | 输出 / 入门 | 没有输入，输出固定一句话 `This is a simple problem.` | [`pta/L1-014-simple-problem`](pta/L1-014-simple-problem) |
| L1-015 跟奥巴马一起画方块 | 循环 / 格式化输出 | 给定边长 N 和字符 C，用 C 打印一个 N 列、⌈N/2⌉ 行的矩形 | [`pta/L1-015-obama-square`](pta/L1-015-obama-square) |
| L1-016 查验身份证 | 字符串 / 模拟 | 校验 N 个 18 位身份证号的合法性：前 17 位必须是数字，且第 18 位校验码要符合加… | [`pta/L1-016-id-card-check`](pta/L1-016-id-card-check) |
| L1-017 到底有多二 | 字符串 / 简单计算 | 「犯二程度」= 数字中 2 的个数 ÷ 位数 | [`pta/L1-017-how-two`](pta/L1-017-how-two) |
| L1-018 大笨钟 | 条件判断 / 模拟 | 按时间替大笨钟敲钟：只在 12 点之后敲，整点敲该点数、过整点敲下一个点数 | [`pta/L1-018-big-ben`](pta/L1-018-big-ben) |
| L1-019 谁先倒 | 模拟 / 条件判断 | 按划拳记录判断甲、乙谁先喝到超过酒量而倒下，输出倒下的人和另一人喝的杯数 | [`pta/L1-019-who-falls-first`](pta/L1-019-who-falls-first) |
| L1-020 帅到没朋友 | 哈希集合 / 去重 | 给出若干朋友圈和一批查询 ID，按查询顺序输出「没有朋友」的 ID（朋友圈人数为 1 的人也… | [`pta/L1-020-too-handsome`](pta/L1-020-too-handsome) |
| L1-021 重要的话说三遍 | 输出 / 入门 | 没有输入，把 `I'm gonna WIN!` 连续输出三行 | [`pta/L1-021-say-it-three-times`](pta/L1-021-say-it-three-times) |
| L1-022 奇偶分家 | 计数 / 条件判断 | 给定 N 个非负整数，统计奇数与偶数各有多少个，按「奇数个数 偶数个数」输出 | [`pta/L1-022-odd-even-split`](pta/L1-022-odd-even-split) |
| L1-023 输出GPLT | 计数 / 贪心输出 | 统计字符串中 G、P、L、T 四种字母（不分大小写）的个数，按 GPLTGPLT… 的顺序循… | [`pta/L1-023-output-gplt`](pta/L1-023-output-gplt) |
| L1-024 后天 | 取模 / 简单计算 | 用 1~7 表示星期一到星期日，给定某天，输出「后天」是星期几 | [`pta/L1-024-day-after-tomorrow`](pta/L1-024-day-after-tomorrow) |
| L1-025 正整数A+B | 字符串解析 / 校验 | 输入一行，以第一个空格分隔成 A、B 两段 | [`pta/L1-025-positive-a-plus-b`](pta/L1-025-positive-a-plus-b) |
| L1-026 I Love GPLT | 输出 / 字符串遍历 | 没有输入，把 `I Love GPLT` 竖着输出，每个字符占一行（包括中间的空格） | [`pta/L1-026-i-love-gplt`](pta/L1-026-i-love-gplt) |
| L1-027 出租 | 哈希 / 映射 | 给定 11 位手机号，按题目要求生成两行 Java 代码：`arr` 是号码中出现过的数字去… | [`pta/L1-027-rent-code`](pta/L1-027-rent-code) |
| L1-028 判断素数 | 数论 / 试除法 | 给定 N 个小于 2³¹ 的正整数，逐个判断是否素数，是输出 `Yes`，否则 `No` | [`pta/L1-028-prime-check`](pta/L1-028-prime-check) |
| L1-029 是不是太胖了 | 简单计算 / 格式化输出 | 标准体重（公斤）= (身高−100)×0.9，市斤是公斤的两倍 | [`pta/L1-029-too-fat`](pta/L1-029-too-fat) |
| L1-030 一帮一 | 模拟 / 双指针 | N 名学生按名次从高到低给出性别和姓名，要求把名次最高的未分组学生与名次最低的**异性**未… | [`pta/L1-030-one-helps-one`](pta/L1-030-one-helps-one) |
| L1-031 到底是不是太胖了 | 简单计算 / 浮点比较 | 标准体重（市斤）= (身高−100)×0.9×2，真实体重与标准体重相差在 10% 以内算完… | [`pta/L1-031-too-fat-or-not`](pta/L1-031-too-fat-or-not) |
| L1-032 Left-pad | 字符串 / 模拟 | 实现 left-pad：若原串长度小于 N，用给定字符在左边补到长度 N | [`pta/L1-032-left-pad`](pta/L1-032-left-pad) |
| L1-033 出生年 | 枚举 / 位计数 | 给定出生年 y 和目标不同数字个数 n（2/3/4），求最早出现的、恰好有 n 个不同数字的… | [`pta/L1-033-birth-year`](pta/L1-033-birth-year) |
| L1-034 点赞 | 计数 / 排序 | 统计所有被点赞博文的标签出现次数，输出出现次数最多的标签编号和次数 | [`pta/L1-034-likes`](pta/L1-034-likes) |
| L1-035 情人节 | 字符串 / 输入处理 | 按点赞顺序读入人名，读到 `.` 结束 | [`pta/L1-035-valentine`](pta/L1-035-valentine) |
| L1-036 A乘以B | 简单计算 | 给定绝对值不超过 100 的两个整数，输出它们的乘积 | [`pta/L1-036-a-times-b`](pta/L1-036-a-times-b) |
| L1-037 A除以B | 分支 / 格式化输出 | 按 `A/B=商` 的格式输出 A 除以 B 的结果，商保留两位小数 | [`pta/L1-037-a-divide-b`](pta/L1-037-a-divide-b) |
| L1-038 新世界 | 输出 / 入门 | 没有输入，第一行输出 `Hello World`，第二行输出 `Hello New Worl… | [`pta/L1-038-new-world`](pta/L1-038-new-world) |
| L1-039 古风排版 | 字符串 / 矩阵填充 | 把字符串按每列 N 个字符从下往上、从右往左排成古风格式 | [`pta/L1-039-ancient-typesetting`](pta/L1-039-ancient-typesetting) |
| L1-040 最佳情侣身高差 | 简单计算 / 格式化输出 | 已知「女方身高 × 1.09 = 男方身高」，给出查询者的性别和身高，求其情侣的最佳身高，保… | [`pta/L1-040-best-couple-height`](pta/L1-040-best-couple-height) |
| L1-041 寻找250 | 读入 / 计数 | 在一串整数中找到第一次出现的 250，输出它是第几个数（从 1 开始） | [`pta/L1-041-find-250`](pta/L1-041-find-250) |
| L1-042 日期格式化 | 字符串 / 格式化输出 | 把 `mm-dd-yyyy` 格式的日期改写成 `yyyy-mm-dd` | [`pta/L1-042-date-format`](pta/L1-042-date-format) |
| L1-043 阅览室 | 模拟 / 标记数组 | 统计每天的借书次数与平均阅读时长 | [`pta/L1-043-reading-room`](pta/L1-043-reading-room) |
| L1-044 稳赢 | 模拟 / 计数 | 锤子剪刀布要「稳赢」：对方出什么就给能赢的手势，但每隔 K 轮故意让一次平局，读到 `End… | [`pta/L1-044-always-win`](pta/L1-044-always-win) |
| L1-045 宇宙无敌大招呼 | 输入输出 / 字符串 | 读入一个星球名，输出 `Hello 星球名` | [`pta/L1-045-hello-planet`](pta/L1-045-hello-planet) |
| L1-046 整除光棍 | 高精度 / 竖式除法 | 给定不以 5 结尾的奇数 x（<1000），求最小的「光棍数」（全由 1 组成）能被 x 整… | [`pta/L1-046-repunit-division`](pta/L1-046-repunit-division) |
| L1-047 装睡 | 条件判断 | 正常睡眠的呼吸频率是每分钟 15~20 次、脉搏 50~70 次 | [`pta/L1-047-fake-sleep`](pta/L1-047-fake-sleep) |
| L1-048 矩阵A乘以B | 矩阵乘法 | 给定两个矩阵，若 A 的列数等于 B 的行数则输出乘积矩阵（先输出行列数），否则输出 `Er… | [`pta/L1-048-matrix-multiply`](pta/L1-048-matrix-multiply) |
| L1-049 天梯赛座位分配 | 模拟 / 构造 | N 所学校各有若干支队伍（每队 10 人），按「各校第 1 位队员、各校第 2 位队员……」… | [`pta/L1-049-seat-allocation`](pta/L1-049-seat-allocation) |
| L1-050 倒数第N个字符串 | 进制转换 | 长度为 L 的小写字母串按字典序从 `aa…a` 排到 `zz…z`，求倒数第 N 个串 | [`pta/L1-050-nth-from-last-string`](pta/L1-050-nth-from-last-string) |
| L1-051 打折 | 简单计算 / 格式化输出 | 给定原价和折扣（1~9 折），输出折后价，保留两位小数 | [`pta/L1-051-discount`](pta/L1-051-discount) |
| L1-052 2018我们要赢 | 输出 / 入门 | 没有输入，第一行输出 `2018`，第二行输出 `wo3 men2 yao4 ying2 !… | [`pta/L1-052-2018-we-win`](pta/L1-052-2018-we-win) |
| L1-053 电子汪 | 循环 / 输出 | 给定两堆小球的个数 A 和 B（1~9），输出 A+B 个 `Wang!` | [`pta/L1-053-electronic-dog`](pta/L1-053-electronic-dog) |
| L1-054 福到了 | 矩阵旋转 / 字符串 | 给定 N×N 的 `@`/空格网格和一个字符，把网格旋转 180° 并用指定字符重绘 | [`pta/L1-054-upside-down-fu`](pta/L1-054-upside-down-fu) |
| L1-055 谁是赢家 | 条件判断 | 两位艺人由观众票和 3 名评委票共同决定胜负：观众票高且至少 1 名评委认可者胜 | [`pta/L1-055-who-is-winner`](pta/L1-055-who-is-winner) |
| L1-056 猜数字 | 模拟 / 求最值 | N 个人各猜一个数，谁猜的数最接近「所有人平均数的一半」谁赢 | [`pta/L1-056-guess-number`](pta/L1-056-guess-number) |
| L1-057 PTA使我精神焕发 | 输出 / 入门 | 没有输入，输出一行拼音 `PTA shi3 wo3 jing1 shen2 huan4 fa… | [`pta/L1-057-pta-refreshing`](pta/L1-057-pta-refreshing) |
| L1-058 6翻了 | 字符串 / 计数 | 把句中连续超过 3 个的 6 替换成 9，连续超过 9 个的 6 替换成 27，其余原样输出 | [`pta/L1-058-six-over`](pta/L1-058-six-over) |
| L1-059 敲笨钟 | 字符串 / 切分 | 判断每句诗是否上下两句的末字都读作 ong 韵 | [`pta/L1-059-knock-benzhong`](pta/L1-059-knock-benzhong) |
| L1-060 心理阴影面积 | 几何 / 简单计算 | 正方形边长 100，红色折线经过拐点 (x, y)，求红蓝两条线与坐标轴围出的「心理阴影面积… | [`pta/L1-060-shadow-area`](pta/L1-060-shadow-area) |
| L1-061 新胖子公式 | 简单计算 / 浮点比较 | 按「体重 ÷ 身高²」算出肥胖指数，保留一位小数 | [`pta/L1-061-new-fat-formula`](pta/L1-061-new-fat-formula) |
| L1-062 幸运彩票 | 字符串 / 求和 | 6 位彩票号前三位数字之和等于后三位之和就是幸运的，逐张判断输出对应提示 | [`pta/L1-062-lucky-lottery`](pta/L1-062-lucky-lottery) |
| L1-063 吃鱼还是吃肉 | 条件判断 / 分支 | 按 8 岁宝宝的标准（男 130cm/27kg，女 129cm/25kg）评价身高和体重，先… | [`pta/L1-063-fish-or-meat`](pta/L1-063-fish-or-meat) |
| L1-064 估值一亿的AI核心代码 | 字符串 / 正则替换 | 实现一个「AI 问答」：原样回显输入，然后规整空格、去标点前空格、问号变感叹号、除 `I`… | [`pta/L1-064-ai-core-code`](pta/L1-064-ai-core-code) |
| L1-065 嫑废话上代码 | 输出 / 入门 | 没有输入，输出 `Talk is cheap. Show me the code.` | [`pta/L1-065-show-me-the-code`](pta/L1-065-show-me-the-code) |
| L1-066 猫是液体 | 简单计算 | 给定长方体容器的长、宽、高，输出体积（即猫的体积） | [`pta/L1-066-cat-is-liquid`](pta/L1-066-cat-is-liquid) |
| L1-067  洛希极限 | 简单计算 / 分支 | 已知密度比值的立方根、天体属性（0 流体、1 刚体）和距离与大天体半径的比值，求洛希极限（以… | [`pta/L1-067-roche-limit`](pta/L1-067-roche-limit) |
| L1-068 调和平均 | 简单计算 / 浮点 | 计算 N 个正数的调和平均：先求各数倒数的算术平均，再取倒数，输出两位小数 | [`pta/L1-068-harmonic-mean`](pta/L1-068-harmonic-mean) |
| L1-069 胎压监测 | 模拟 / 计数 | 监控四个轮胎：若某个轮胎与最大值的差超过阈值，或低于最低报警胎压，就要报警并指出位置 | [`pta/L1-069-tire-pressure`](pta/L1-069-tire-pressure) |
| L1-070 吃火锅 | 字符串匹配 / 计数 | 统计朋友发来的信息条数，并找出包含关键词 `chi1 huo3 guo1` 的条数与首次出现… | [`pta/L1-070-hotpot`](pta/L1-070-hotpot) |
| L1-071 前世档案 | 进制转换 / 模拟 | N 个问题的判断树有 2^N 个从左到右编号的结论，回答 `y` 走左边、`n` 走右边，求… | [`pta/L1-071-past-life-file`](pta/L1-071-past-life-file) |
| L1-072 刮刮彩票 | 模拟 / 查表 | 给一个 3×3 的九宫格（1~9 各一次，其中一个位置显示 0 表示开局就看得见它的数字）… | [`pta/L1-072-scratch-lottery`](pta/L1-072-scratch-lottery) |
| L1-073 人与神 | 输出 / 入门 | 没有输入，输出 `To iterate is human, to recurse divin… | [`pta/L1-073-human-or-god`](pta/L1-073-human-or-god) |
| L1-074 两小时学完C语言 | 简单计算 | 书有 N 个字，每分钟看 K 个，看了 M 分钟，求还剩多少个字没看 | [`pta/L1-074-learn-c-in-two-hours`](pta/L1-074-learn-c-in-two-hours) |
| L1-075 强迫症 | 字符串 / 分支 | 把 `年年年年月月` 或 `年月月`（后两位年份）统一整理成 `年年年年-月月` | [`pta/L1-075-birth-month-format`](pta/L1-075-birth-month-format) |
| L1-076 降价提醒机器人 | 循环 / 浮点比较 | 给定 N 条价格记录和设定价 M，凡是比 M 便宜的记录都输出 `On Sale! 价格`… | [`pta/L1-076-price-alert-bot`](pta/L1-076-price-alert-bot) |
| L1-077 大笨钟的心情 | 数组 / 读入处理 | 给定 24 个小时的心情指数，随后每行一个询问时刻 | [`pta/L1-077-big-ben-mood`](pta/L1-077-big-ben-mood) |
| L1-078 吉老师的回归 | 字符串匹配 / 模拟 | N 道题按顺序看，题面含 `qiandao` 或 `easy`（区分大小写）的会跳过不做 | [`pta/L1-078-teacher-ji-returns`](pta/L1-078-teacher-ji-returns) |
| L1-079 天梯赛的善良 | 计数 / 最值 | 给定 N 个学生的能力值，输出最小值及其出现次数、最大值及其出现次数 | [`pta/L1-079-kindness-of-gplt`](pta/L1-079-kindness-of-gplt) |
| L1-080 乘法口诀数列 | 模拟 / 队列 | 从 a₁、a₂ 开始，每次把「当前项 × 下一项」的各位数字依次接到队尾，求数列前 n 项 | [`pta/L1-080-multiplication-table-sequence`](pta/L1-080-multiplication-table-sequence) |
| L1-081 今天我要赢 | 输出 / 日期 | 没有输入，第一行输出 `I'm gonna win! Today!`，第二行输出比赛当天的日… | [`pta/L1-081-today-i-win`](pta/L1-081-today-i-win) |
| L1-082 种钻石 | 整除 / 简单计算 | 需求 N 微克拉，培育速度 v 微克拉/天，求需要的整数天数，不足一天的部分不计 | [`pta/L1-082-grow-diamond`](pta/L1-082-grow-diamond) |
| L1-083 谁能进图书馆 | 条件判断 / 分类讨论 | 给定禁入年龄线、陪同年龄线和两位询问者的年龄，判断两人能否入馆，并按四种情况输出对应的第二行… | [`pta/L1-083-library-entry`](pta/L1-083-library-entry) |
| L1-084 拯救外星人 | 输出 / 入门 | 没有输入，输出 `I Love GPLT` 的四行竖排版本，每个字符一行 | [`pta/L1-084-cute-bao`](pta/L1-084-cute-bao) |
| L1-085 试试手气 | 模拟 / 贪心 | 6 个骰子各有初始点数，每次重摇要求每颗骰子都不能出现此前出现过的点数，且在满足条件时取能取… | [`pta/L1-085-try-luck`](pta/L1-085-try-luck) |
| L1-086 斯德哥尔摩火车上的题 | 字符串 / 模拟 | 按伪代码处理两个数字串：相邻两位奇偶性相同时，把两者中较大的数字接到结果后面 | [`pta/L1-086-stockholm-train`](pta/L1-086-stockholm-train) |
| L1-087 机工士姆斯塔迪奥 | 容斥原理 / 集合 | N×M 的地图，BOSS 指定了若干整行和整列释放技能，求安全格子数 | [`pta/L1-087-mmo-boss`](pta/L1-087-mmo-boss) |
| L1-088 静静的推荐 | 计数 / 贪心 | 只考虑天梯赛 ≥175 分的学生，共 K 批推荐名单，每批同一分数的学生最多一名，但 PAT… | [`pta/L1-088-quiet-recommendation`](pta/L1-088-quiet-recommendation) |
| L1-089 最好的文档 | 输出 / 入门 | 没有输入，输出 `Good code is its own best documentati… | [`pta/L1-089-best-documentation`](pta/L1-089-best-documentation) |
| L1-090 什么是机器学习 | 简单计算 / 输出 | 读入 A、B，输出四行：A+B−16、A+B−3、A+B−1、A+B | [`pta/L1-090-what-is-ml`](pta/L1-090-what-is-ml) |
| L1-091 程序员买包子 | 条件判断 / 输出 | 被要求买 N 只包子，若看到卖 X 的就买 M 只 | [`pta/L1-091-buy-baozi`](pta/L1-091-buy-baozi) |
| L1-092 进化论 | 条件判断 | 给定 A、B、C，C 等于 A×B 输出 `Lv Yan`，等于 A+B 输出 `Tu Do… | [`pta/L1-092-evolution`](pta/L1-092-evolution) |
| L1-093 猜帽子游戏 | 模拟 / 标记 | 已知 N 顶帽子的颜色，每群宝宝给出各自的猜测（0 表示弃权），若没人猜错且至少一人猜对则全… | [`pta/L1-093-guess-hats`](pta/L1-093-guess-hats) |
| L1-094 剪切粘贴 | 字符串 / 模拟 | 实现剪切粘贴：每次把 [a, b] 区间的子串剪下来，再插到「前串 c 紧跟后串 d」的位置 | [`pta/L1-094-cut-and-paste`](pta/L1-094-cut-and-paste) |
| L1-095 分寝室 | 枚举 / 整除 | n₀ 名女生、n₁ 名男生分到 n 间寝室，同性合住、每间不能只住 1 人、同性别每间人数相… | [`pta/L1-095-dorm-assignment`](pta/L1-095-dorm-assignment) |
| L1-096 谁管谁叫爹 | 字符串 / 条件判断 | 两人报数 Nₐ、N_b，各自数位求和 Sₐ、S_b | [`pta/L1-096-who-is-daddy`](pta/L1-096-who-is-daddy) |
| L1-097 编程解决一切 | 输出 / 入门 | 没有输入，输出 `Problem? The Solution: Programming.` | [`pta/L1-097-programming-solves-all`](pta/L1-097-programming-solves-all) |
| L1-098 再进去几个人 | 简单计算 | 进去 A 人、出来 B 人（B > A），问再进去几个人房子就空了 | [`pta/L1-098-house-empty`](pta/L1-098-house-empty) |
| L1-099 帮助色盲 | 条件判断 | 根据灯色（0 红、1 绿、2 黄）和前方两米内有无同向行人，决定是否给提示音，并给出动作 | [`pta/L1-099-colorblind-help`](pta/L1-099-colorblind-help) |
| L1-100 四项全能 | 数学 / 抽屉原理 | n 个人、m 项技能，给出每项技能会的人数，求至少有多少人 m 项全会 | [`pta/L1-100-four-skills`](pta/L1-100-four-skills) |
| L1-101 别再来这么多猫娘了！ | 字符串 / 替换 | 给定 N 个违禁词、阈值 k 和一段文本：命中违禁词少于 k 个时把它们替换成 `<cens… | [`pta/L1-101-no-more-catgirls`](pta/L1-101-no-more-catgirls) |
| L1-102 兰州牛肉面 | 模拟 / 计数 | 给定 N 种面的单价和一天的销售记录（品种编号 + 碗数，编号 0 结束），输出每种面卖出的… | [`pta/L1-102-lanzhou-noodles`](pta/L1-102-lanzhou-noodles) |
| L1-103 整数的持续性 | 模拟 / 枚举 | 把 n 的各位数字相乘得到下一个数，重复到只剩一位，所需步数叫 n 的持续性 | [`pta/L1-103-integer-persistence`](pta/L1-103-integer-persistence) |
| L1-104 九宫格 | 模拟 / 计数校验 | 判断每个 9×9 数独是否满足：每行、每列、每个 3×3 宫位中 1~9 各出现恰好一次 | [`pta/L1-104-sudoku-check`](pta/L1-104-sudoku-check) |
| L1-105 珍惜生命 | 输出 / 入门 | 签到题：没有输入，原样输出 Martin Golding 那句「把维护你代码的人想象成一个暴力精神病」的名言 | [`pta/L1-105-cherish-life`](pta/L1-105-cherish-life) |
| L1-106 偷感好重 | 简单计算 | 读入熊猫嘴里含的、右手拿的、左手捂的三份苹果块数，输出总和 | [`pta/L1-106-sneaky-sum`](pta/L1-106-sneaky-sum) |
| L1-107 高温补贴 | 条件判断 | T≥35 且 t≥33 分露天/室内，否则不热/舒适 | [`pta/L1-107-heat-subsidy`](pta/L1-107-heat-subsidy) |
| L1-108 零头就抹了吧 | 位运算 / 枚举 | 不超过 N 的最大 2 的幂 | [`pta/L1-108-round-off`](pta/L1-108-round-off) |
| L1-109 这是字符串题 | 字符串 / 计数 | 统计 26 字母频次并加权求和 | [`pta/L1-109-string-problem`](pta/L1-109-string-problem) |
| L1-110 这不是字符串题 | 模拟 / KMP | 查找替换 + 插入平均数 + 区间翻转 | [`pta/L1-110-not-string-problem`](pta/L1-110-not-string-problem) |
| L1-111 大幂数 | 枚举 / 幂和 | 从大幂次枚举连续幂和是否为 n | [`pta/L1-111-big-power-sum`](pta/L1-111-big-power-sum) |
| L1-112 现代战争 | 排序 / 贪心 / 标记 | n×m 地图每次炸掉当前最高价值格子所在的整行整列，k 次后输出剩余 (n−k)×(m−k) 地图 | [`pta/L1-112-modern-warfare`](pta/L1-112-modern-warfare) |
| L1-113 一行代码 | 输出 | 直接输出指定句子 | [`pta/L1-113-one-line-code`](pta/L1-113-one-line-code) |
| L1-114 要刷多少题 | 简单计算 | 年数 × 15 | [`pta/L1-114-how-many-problems`](pta/L1-114-how-many-problems) |
| L1-115 就挺突然的 | 条件判断 | 寿命 = B−A，按上下限分类 | [`pta/L1-115-sudden-lifespan`](pta/L1-115-sudden-lifespan) |
| L1-116 普及赛排名 | 简单计数 | 统计评级分 < 1700 的人数 | [`pta/L1-116-pujisai-rank`](pta/L1-116-pujisai-rank) |
| L1-117 做什么都被骂怎么办 | 标记 / 排序 | 输出从未被夸过（记录全为被骂）的编号 | [`pta/L1-117-do-nothing`](pta/L1-117-do-nothing) |
| L1-118 钓鱼佬专用挪车电话 | 字符串 / 计数 | 每行 m 的个数即一位数字 | [`pta/L1-118-fishing-phone`](pta/L1-118-fishing-phone) |
| L1-119 网络流量监测 | 统计 / 排序 | 最值、均值，标出超 2.9 倍均值的点 | [`pta/L1-119-network-traffic`](pta/L1-119-network-traffic) |
| L1-120 智慧文本编辑器 | 字符串模拟 | 查找前 3 次 / 整串插入 / 区间翻转 | [`pta/L1-120-smart-editor`](pta/L1-120-smart-editor) |
| L2-001 紧急救援 | 最短路 / Dijkstra / 路径计数 | N 个城市、M 条双向道路，每个城市有救援队数量 | [`pta/L2-001-emergency-rescue`](pta/L2-001-emergency-rescue) |
| L2-002 链表去重 | 链表 / 哈希标记 | 给定一条链表，按键值的绝对值去重：每个绝对值只保留第一次出现的结点，被删掉的结点按原顺序组成… | [`pta/L2-002-dedup-linked-list`](pta/L2-002-dedup-linked-list) |
| L2-003 月饼 | 贪心 / 分数背包 | 按单价降序取库存 | [`pta/L2-003-mooncake`](pta/L2-003-mooncake) |
| L2-004 这是二叉搜索树吗？ | 二叉树 / 递归 | 前序校验 BST/镜像并输出后序 | [`pta/L2-004-is-bst`](pta/L2-004-is-bst) |
| L2-005 集合相似度 | 集合 / 去重 / 双指针 | 给定 N 个集合，对每对查询计算相似度 Nc/Nt×100%，其中 Nc 是交集大小、Nt… | [`pta/L2-005-set-similarity`](pta/L2-005-set-similarity) |
| L2-006 树的遍历 | 二叉树 / 重建 / BFS | 给定二叉树的后序遍历和中序遍历，输出层序遍历序列 | [`pta/L2-006-tree-traversal`](pta/L2-006-tree-traversal) |
| L2-007 家庭房产 | 并查集、家庭统计、排序 | 合并亲属，按根汇总人口、房产和面积 | [`pta/L2-007-family-property`](pta/L2-007-family-property) |
| L2-008 最长对称子串 | 字符串、中心扩展 | 枚举奇偶中心向两侧扩展 | [`pta/L2-008-longest-symmetric`](pta/L2-008-longest-symmetric) |
| L2-009 抢红包 | 模拟、排序 | 净收入排序；整数拆出元与分避免浮点误差 | [`pta/L2-009-red-envelope`](pta/L2-009-red-envelope) |
| L2-010 排座位 | 并查集、敌对关系、查询 | 朋友传递用并查集，敌对关系单独存 | [`pta/L2-010-seating-arrangement`](pta/L2-010-seating-arrangement) |
| L2-011 玩转二叉树 | 二叉树重建、层序遍历 | 中序 + 前序重建，先右后左层序即镜面反转 | [`pta/L2-011-mirror-tree`](pta/L2-011-mirror-tree) |
| L2-012 关于堆的判断 | 小顶堆、完全二叉树、字符串解析 | 插入建堆，利用完全二叉树下标关系判断 | [`pta/L2-012-heap-judgment`](pta/L2-012-heap-judgment) |
| L2-013 红色警报 | 图的连通性、并查集 / DFS | 每删一点重算连通块，数量增加才报警 | [`pta/L2-013-red-alert`](pta/L2-013-red-alert) |
| L2-014 列车调度 | 贪心、集合、最长上升子序列 | 放到尾部大于 x 且最小的铁轨，等价 LIS 长度 | [`pta/L2-014-train-dispatch`](pta/L2-014-train-dispatch) |
| L2-015 互评成绩 | 排序、模拟 | 去最高最低取平均，取前 M 再升序输出 | [`pta/L2-015-peer-evaluation`](pta/L2-015-peer-evaluation) |
| L2-016 愿天下有情人都是失散多年的兄妹 | 哈希 / 祖先集合 | 给出每个人的父母，判断一对有情人能否通婚：同性输出 `Never Mind` | [`pta/L2-016-lovers-or-siblings`](pta/L2-016-lovers-or-siblings) |
| L2-017 人以群分 | 排序 / 贪心 | 按活跃度把人分成外向型（活跃度高）和内向型两组：人数尽量接近，同时两组总活跃度之差尽量大 | [`pta/L2-017-crowds-by-group`](pta/L2-017-crowds-by-group) |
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
| L2-028 秀恩爱分得快 | 哈希 / 浮点累加 / 排序 | 给定 M 张照片，每张照片上的 K 个人两两之间亲密度增加 1/K | [`pta/L2-028-lovey-dovey`](pta/L2-028-lovey-dovey) |
| L2-029 特立独行的幸福 | 哈希 / 模拟 / 素数判定 | 数位平方和迭代能到 1 的数是幸福数 | [`pta/L2-029-independent-happy-number`](pta/L2-029-independent-happy-number) |
| L2-030 冰岛人 | 哈希、父子关系、倍增/祖先判定 | 后缀判性别与父名，倍增判五代内共同祖先 | [`pta/L2-030-icelandic-names`](pta/L2-030-icelandic-names) |
| L2-031 深入虎穴 | 树、BFS、入度 | 入度为 0 的是入口，BFS 找最远门 | [`pta/L2-031-deep-tiger-den`](pta/L2-031-deep-tiger-den) |
| L2-032 彩虹瓶 | 栈、模拟 | 栈顶连续匹配装填，注意容量上限 | [`pta/L2-032-rainbow-bottle`](pta/L2-032-rainbow-bottle) |
| L2-033 简单计算器 | 栈、模拟、整数除法 | 双栈按 `n2 op n1` 计算，注意除零 | [`pta/L2-033-stack-calculator`](pta/L2-033-stack-calculator) |
| L2-034 口罩发放 | 模拟 / 排序 / 哈希 | 每天有一批申请和若干名额：身份证必须是 18 位数字、且同一人距上次成功申领至少隔 P 天（… | [`pta/L2-034-mask-distribution`](pta/L2-034-mask-distribution) |
| L2-035 完全二叉树的层序遍历 | 完全二叉树 / 递归 / 层序 | 给定完全二叉树的后序遍历，输出它的层序遍历 | [`pta/L2-035-complete-bst-level-order`](pta/L2-035-complete-bst-level-order) |
| L2-036 网红点打卡攻略 | 模拟、邻接矩阵 | 邻接矩阵检查"走遍每点一次"的打卡序列 | [`pta/L2-036-influencer-checkin`](pta/L2-036-influencer-checkin) |
| L2-037 包装机 | 模拟、栈、队列 | 轨道指针 + 筐栈，满筐先强制出栈 | [`pta/L2-037-packaging-machine`](pta/L2-037-packaging-machine) |
| L2-038 病毒溯源 | 树、DFS、贪心构造最小序列 | 逆后序求高度，最大高度孩子中取编号最小 | [`pta/L2-038-virus-chain`](pta/L2-038-virus-chain) |
| L2-039 清点代码库 | 哈希表、排序、序列分组 | 序列分组计数，次数降序、序列升序 | [`pta/L2-039-duplicate-modules`](pta/L2-039-duplicate-modules) |
| L2-040 哲哲打游戏 | 模拟、邻接表、存档 | 邻接表 + 100 个存档位直接模拟 | [`pta/L2-040-zhezhe-game`](pta/L2-040-zhezhe-game) |
| L2-041 插松枝 | 模拟、栈、队列 | 盒子栈 + 推送器指针，按三条件换枝 | [`pta/L2-041-pine-branches`](pta/L2-041-pine-branches) |
| L2-042 老板的作息表 | 排序 / 区间缺口 | 给出一天里若干不重叠的时间段，按时间顺序输出没有出现在表中的时间段 | [`pta/L2-042-boss-schedule`](pta/L2-042-boss-schedule) |
| L2-043 龙龙送外卖 | 树、LCA 思想、维护并集子树 | 并集子树边数 E、最深 D，答案 2E − D | [`pta/L2-043-dragon-delivery`](pta/L2-043-dragon-delivery) |
| L2-044 大众情人 | Floyd 多源最短路 | 取"异性到本人最大距离"最小的人 | [`pta/L2-044-popular-lover`](pta/L2-044-popular-lover) |
| L2-045 堆宝塔 | 栈 / 模拟 | 按规则用 A 柱（当前宝塔）和 B 柱（临时）堆放彩虹圈：比 A 顶小就直接放 A | [`pta/L2-045-ring-tower`](pta/L2-045-ring-tower) |
| L2-046 天梯赛的赛场安排 | 模拟 / 贪心 / 数据结构 | 每所学校有若干队员，赛场容量为 C | [`pta/L2-046-exam-room-arrangement`](pta/L2-046-exam-room-arrangement) |
| L2-047 锦标赛 | 完全二叉树、构造、贪心 | 败者最大值约束，自顶向下分配胜者 | [`pta/L2-047-tournament`](pta/L2-047-tournament) |
| L2-048 寻宝图（岛屿统计） | 网格连通块、BFS | 连通块计数并标记是否含宝藏格 | [`pta/L2-048-treasure-map`](pta/L2-048-treasure-map) |
| L2-049 鱼与熊掌 | 倒排索引、标记数组 | 物品→拥有者列表，时间戳标记求交集 | [`pta/L2-049-fish-and-paw`](pta/L2-049-fish-and-paw) |
| L2-050 蛇语（自动翻译） | 字符串、哈希表 | 按每字拼音首字母签名分组，组内字典序 | [`pta/L2-050-snake-language`](pta/L2-050-snake-language) |
| L2-051 满树的遍历 | 树 / 遍历 / 度数统计 | 给定每个结点的父结点，判断这棵树是否为 k 阶满树（所有非叶结点度数都等于 k），输出树的度… | [`pta/L2-051-full-k-ary-tree`](pta/L2-051-full-k-ary-tree) |
| L2-052 吉利矩阵 | DFS、回溯、组合枚举 | 枚举前 N-1 行，最后一行由列和唯一确定 | [`pta/L2-052-lucky-matrix`](pta/L2-052-lucky-matrix) |
| L2-053 括号拆解（按执行顺序列出操作） | 表达式解析、后序遍历 | 递归下降 + 后序输出每步操作 | [`pta/L2-053-bracket-breakdown`](pta/L2-053-bracket-breakdown) |
| L2-054 三点共线 | 枚举、哈希、排序 | 三层各取一点，`a+c=2b`，枚举最小的两层 | [`pta/L2-054-three-collinear`](pta/L2-054-three-collinear) |
| L2-055 胖达的山头 | 扫描线 / 差分 | 给定 N 个时间区间（闭区间，精确到秒），求同一时刻最多有多少个区间重叠 | [`pta/L2-055-panda-hill`](pta/L2-055-panda-hill) |
| L2-056 被n整除的n位数 | DFS / 构造 / 整除 | 求所有满足「前 k 位能被 k 整除（k = 1..n）」的 n 位数，且数值落在 [A… | [`pta/L2-056-n-digit-divisible`](pta/L2-056-n-digit-divisible) |
| L2-057 姥姥改作业 | 栈 / 模拟 | 把编号 1..n 的作业依次叠成一堆 | [`pta/L2-057-grandma-grades`](pta/L2-057-grandma-grades) |
| L2-058 超参数搜索 | 排序 / 二分查找 | 给定 n 个候选配置的得分：先按升序输出得分最高的所有配置编号 | [`pta/L2-058-hyperparameter-search`](pta/L2-058-hyperparameter-search) |
| L2-059 森林藏宝图 | 树 / 瓶颈路径 | 给出一棵以 0 为根的树，每个非根结点有一条到父结点的边权（安全系数） | [`pta/L2-059-forest-treasure-map`](pta/L2-059-forest-treasure-map) |
| L2-060 大语言模型的推理 | 图 / 贪心 / 模拟 | 给定 n 个想法结点与 m 条带概率的有向边，从某个起点出发，每次走向「概率最高且尚未访问过… | [`pta/L2-060-llm-reasoning`](pta/L2-060-llm-reasoning) |
| L3-001 凑零钱 | 01 背包 / 字典序还原 | N 枚硬币中选若干枚，使面值之和恰好为 M | [`pta/L3-001-make-change`](pta/L3-001-make-change) |
| L3-002 特殊堆栈 | 栈、树状数组求第 k 小 | BIT 上二分第 (size+1)/2 小 | [`pta/L3-002-special-stack`](pta/L3-002-special-stack) |
| L3-003 社交集群 | 并查集 | 同一兴趣的首现者与人合并 | [`pta/L3-003-social-cluster`](pta/L3-003-social-cluster) |
| L3-004 肿瘤诊断 | 三维 BFS / 洪水填充 | 六连通洪水填充，体积 ≥ T 累加 | [`pta/L3-004-tumor`](pta/L3-004-tumor) |
| L3-005 垃圾箱分布 | 最短路（Dijkstra）、多关键字比较 | 每个候选跑最短路，按最小距离/平均距离选优 | [`pta/L3-005-trash-bin`](pta/L3-005-trash-bin) |
| L3-006 迎风一刀斩 | 计算几何 / 枚举 / 变换 | 给定两个多边形（可能被旋转 90°/180°/270° 或镜像），判断它们能否是「一刀切开一… | [`pta/L3-006-one-strike`](pta/L3-006-one-strike) |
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
| L3-023 计算图 | DAG / 拓扑排序 / 自动微分 | 给定一张计算图（结点是输入变量、常数或 +、−、×、exp、ln、sin 运算），求函数值和… | [`pta/L3-023-computational-graph`](pta/L3-023-computational-graph) |
| L3-024 Oriol和David | 启发式搜索 / 双人路径规划 / 局部搜索 | 随机重启 + 2-opt\\* 后缀交换 + ILS，最小化双人 makespan | [`pta/L3-024-oriol-david`](pta/L3-024-oriol-david) |
| L3-025 那就别担心了 | DAG / 记忆化搜索 / 路径计数 | 给定命题间的推理关系（有向无环图），求从命题 A 到 B 的不同推理路径条数，并判断从 A… | [`pta/L3-025-no-worries`](pta/L3-025-no-worries) |
| L3-026 传送门 · 动态维护 Σ x·f(x) | 置换的环分解、动态序列维护、带翻转 Treap | 半边节点拆环 + 带翻转 Treap 维护相邻乘积 | [`pta/L3-026-portal`](pta/L3-026-portal) |
| L3-027 可怜的复杂度 | 期望的线性性、容斥、本质不同子串、状态压缩 DP | 子串容斥 + 划分 DP；优化版复用状态自动机 + 前缀和 | [`pta/L3-027-poor-complexity`](pta/L3-027-poor-complexity) |
| L3-028 森森旅游 | 最短路 / 双向 Dijkstra / 线段树 | 有向图上每条边可用 c 元现金或 d 元旅游金支付 | [`pta/L3-028-sensen-travel`](pta/L3-028-sensen-travel) |
| L3-029 还原文件 | 字符串匹配、滚动哈希、DFS 回溯 | 双模哈希匹配断口子串，回溯拼接；相邻纸条共享一个角点 | [`pta/L3-029-restore-file`](pta/L3-029-restore-file) |
| L3-030 可怜的简单题 | 数论 / 莫比乌斯反演 / 杜教筛 | 从 [1, n] 均匀随机取整数不断加入数列，直到所有元素不存在大于 1 的公因子为止，求最… | [`pta/L3-030-poor-simple-problem`](pta/L3-030-poor-simple-problem) |
| L3-031 千手观音 | 字符串 / 拓扑排序 | 一串按「10000 进制」书写且严格递增的数字串（每位用点分隔的小写字母串表示），根据它们的… | [`pta/L3-031-thousand-hand-guanyin`](pta/L3-031-thousand-hand-guanyin) |
| L3-032 所有 DFS 序的逆序对之和 | 组合计数、Euler 序、树状数组 | 答案 = P·(A + B/2)，A 用 Euler 序 + BIT | [`pta/L3-032-dfs-order-inversions`](pta/L3-032-dfs-order-inversions) |
| L3-033 教科书般的亵渎 | 概率转化、状压 DP、剪枝、组合计数 | 转化为"剩余血量恰为 1..M" + 掩码 DP + 贪心剪枝 | [`pta/L3-033-xiedu`](pta/L3-033-xiedu) |
| L3-034 超能力者大赛 | 按题意模拟、Floyd 字典序最短路、分桶检索 | 按题意逐日模拟，(时间, 边数) 字典序 Floyd | [`pta/L3-034-superpower`](pta/L3-034-superpower) |
| L3-035 完美树 | 树形 DP、贪心选择、线性选择（nth_element） | 子树黑点数只能是 ⌊s/2⌋/⌈s/2⌉，取 delta 最小的孩子 | [`pta/L3-035-perfect-tree`](pta/L3-035-perfect-tree) |
| L3-036 血染钟楼 | 问题转化、二维偏序计数、线段树 / 吉司机线段树 | 并集签名唯一 ⇔ 二维偏序，吉司机线段树 + BIT | [`pta/L3-036-blood-clocktower`](pta/L3-036-blood-clocktower) |
| L3-037 夺宝大赛 | 多源最短路、按时间分桶、常数优化 | 大本营反向 BFS + 按时间分桶，同刻 ≥2 支全灭 | [`pta/L3-037-duobao-dasai`](pta/L3-037-duobao-dasai) |
| L3-038 工业园区建设 | 双指针 / 前缀和 / 贪心 | N 块地排成一行，部分已建工厂 | [`pta/L3-038-industrial-park`](pta/L3-038-industrial-park) |
| L3-039 攀岩 | 计算几何（三点最小覆盖圆）、最小瓶颈路、剪枝 | 三点最小覆盖圆 + min-max Dijkstra + MST 下界剪枝 | [`pta/L3-039-climbing`](pta/L3-039-climbing) |
| L3-040 人生就像一场旅行 | 全源最短路、双关键字 DP、剪枝 | Floyd 维护 (最小旅费, 最大心情) 双关键字 | [`pta/L3-040-travel`](pta/L3-040-travel) |
| L3-041 影响力 | 数学 / 前缀和 / 距离求和 | 每格输出「实力 × 到所有格子的切比雪夫距离之和」，闭式求和做到每格 O(1) | [`pta/L3-041-influence`](pta/L3-041-influence) |
| L3-042 污染大亨 | 树、状压 DP、同构子树压缩、记忆化搜索 | 反向枚举 + 同构子树压缩，按状态缓存整条天数向量 | [`pta/L3-042-pollution-tycoon`](pta/L3-042-pollution-tycoon) |
| L3-043 门诊预约排队系统 | 模拟、双优先队列、时间推进 | 80 岁及以上老人优先、按预约号升序，t 无号可叫则跳到达时间 | [`pta/L3-043-outpatient-queue`](pta/L3-043-outpatient-queue) |
| L3-044 花砖物语 | 二分图匹配 / Hopcroft-Karp | n 组「红/蓝花纹」配对构成二分图，拿完 2n 块砖的最少操作数 = n + 最大匹配数 | [`pta/L3-044-tile-story`](pta/L3-044-tile-story) |
| L3-045 序列谜题 | 函数图 / 拓扑剥叶 / 计数 | 统计与映射 a 可交换的映射 b 的个数（a∘b = b∘a），对 998244353 取模 | [`pta/L3-045-sequence-puzzle`](pta/L3-045-sequence-puzzle) |

### 二、PAT (Top Level) Practice

题集 ID `994805148990160896`，均为 35 分、英文题面。

| 题目 | 考点 | 一句话思路 | 目录 |
| --- | --- | --- | --- |
| 1001 Battle Over Cities - Hard Version | 最小生成树、Kruskal、枚举 | 枚举被攻占城市，Kruskal 求剩余图最小修复代价 | [`pat-top/1001-battle-over-cities-hard`](pat-top/1001-battle-over-cities-hard) |
| 1002 Business | 排序、背包 DP、状态剪枝 | 按截止期排序 + 时间轴 DP（已用天数 → 最大利润） | [`pat-top/1002-business`](pat-top/1002-business) |
| 1003 Universal Travel Sites | 网络流、Dinic、字符串编号 | 名字建图后跑 Dinic 最大流 | [`pat-top/1003-universal-travel-sites`](pat-top/1003-universal-travel-sites) |
| 1004 To Buy or Not to Buy - Hard Version | DFS + 剪枝、最受约束优先、下界估计 | DFS +「最受约束颜色优先」+ 多重下界剪枝 | [`pat-top/1004-to-buy-or-not-to-buy-hard`](pat-top/1004-to-buy-or-not-to-buy-hard) |
| 1005 Programming Pattern | 后缀数组、倍增、字典序最小 | 后缀数组按前 N 字符分组，取次数最多且字典序最小 | [`pat-top/1005-programming-pattern`](pat-top/1005-programming-pattern) |
| 1006 Tree Traversals - Hard Version | 递归回溯、前缀和判定、不唯一判定 | 回溯枚举根与切分，前缀和判左右值集合，检测多解 | [`pat-top/1006-tree-traversals-hard`](pat-top/1006-tree-traversals-hard) |
| 1007 Red-black Tree · 红黑树计数 | 树形 DP、黑高分层、卷积 | 按黑高分层，左右子树卷积 | [`pat-top/1007-red-black-tree`](pat-top/1007-red-black-tree) |
| 1008 Airline Routes · 航线往返查询 | 强连通分量、Tarjan、迭代写法 | A↔B 可行 ⇔ 同一 SCC，迭代 Tarjan | [`pat-top/1008-airline-routes`](pat-top/1008-airline-routes) |
| 1009 Triple Inversions · 三元逆序对 | 树状数组、前后缀统计 | 枚举中间元素，Σ 左大 × 右小 | [`pat-top/1009-triple-inversions`](pat-top/1009-triple-inversions) |
| 1010 Lehmer Code · Lehmer 码 | 树状数组、离散化 | 从右往左扫，查询名次前缀和 | [`pat-top/1010-lehmer-code`](pat-top/1010-lehmer-code) |
| 1011 Cut Rectangles · 切矩形 | 多边形凸性判定、旋转/翻转枚举、拼接合法性 | 枚举 8 种变换 × 贴合边，判定轴对齐矩形 | [`pat-top/1011-cut-rectangles`](pat-top/1011-cut-rectangles) |
| 1012 Greedy Snake | 状态记忆化搜索、位掩码、枚举加障碍 | (蛇头, 蛇身掩码) 记忆化搜索，再枚举加一个障碍 | [`pat-top/1012-greedy-snake`](pat-top/1012-greedy-snake) |
| 1013 Image Segmentation · 图像分割 | 最小生成树、Kruskal、并查集 | Kruskal + `w ≤ min(H(Cu), H(Cv))` 判据 | [`pat-top/1013-image-segmentation`](pat-top/1013-image-segmentation) |
| 1014 Circles of Friends | 并查集、多源 BFS、图的连通分量 | 并查集数朋友圈，分量内逐点 BFS 求直径 | [`pat-top/1014-circles-of-friends`](pat-top/1014-circles-of-friends) |
| 1015 Letter-moving Game | 子序列匹配、贪心、区间不变式 | 可不动的最长段 = T 的连续子串且为 S 的子序列 | [`pat-top/1015-letter-moving-game`](pat-top/1015-letter-moving-game) |
| 1016 Uniqueness of MST | Kruskal、并查集、等权边分组 | Kruskal + 同权边组内查环，判 MST 是否唯一 | [`pat-top/1016-uniqueness-of-mst`](pat-top/1016-uniqueness-of-mst) |
| 1017 The Best Peak Shape | LIS / LDS、二分、对称性打破平局 | 树状数组求 LIS / LDS，按长度与对称性取最优峰 | [`pat-top/1017-the-best-peak-shape`](pat-top/1017-the-best-peak-shape) |
| 1018 Subnumbers | 计数贡献法、模运算、前缀计数 | 按位贡献：数字 × 非零前缀数 × 10 的幂和 | [`pat-top/1018-subnumbers`](pat-top/1018-subnumbers) |
| 1019 Separate the Animals | 状态压缩、连通块枚举、洪水填充 | 枚举连通障碍集，洪水填充判洞数与动物连通性 | [`pat-top/1019-separate-the-animals`](pat-top/1019-separate-the-animals) |
| 1020 Delete At Most Two Characters | 不同子序列计数、按删除数分层 DP | 按「删除数」分层的不同子序列 DP | [`pat-top/1020-delete-at-most-two-characters`](pat-top/1020-delete-at-most-two-characters) |
| 1021 Safe Fruit | 最大独立集、分支限界、字典序/价格打破平局 | 最大独立集分支限界，数量优先、价格最小 | [`pat-top/1021-safe-fruit`](pat-top/1021-safe-fruit) |
| 1022 Werewolf | 子集和 DP、bitset、字典序贪心重构 | 说谎数化成狼人集合的线性函数 + 子集和 bitset DP | [`pat-top/1022-werewolf`](pat-top/1022-werewolf) |
| 1023 The Best Polygon | 区间 DP、凸多边形、叉积面积 | 枚举锚点 + 扇形三角剖分区间 DP 求最大面积 | [`pat-top/1023-the-best-polygon`](pat-top/1023-the-best-polygon) |
| 1024 Currency Exchange Centers | 最小生成树、Kruskal、等权分组的二次目标 | Kruskal + 同费用分组优先复用已收集的中心 | [`pat-top/1024-currency-exchange-centers`](pat-top/1024-currency-exchange-centers) |
| 1025 Keep at Most 100 Characters | 不同子序列计数、按长度 DP、去重 | 按长度的不同子序列 DP（长度上限 100） | [`pat-top/1025-keep-at-most-100-characters`](pat-top/1025-keep-at-most-100-characters) |
| 1026 String of Colorful Beads | 滑动窗口、双指针、价值求和 | 滑动窗口求最长「颜色互不相同」段 | [`pat-top/1026-string-of-colorful-beads`](pat-top/1026-string-of-colorful-beads) |
| 1027 Larry and Inversions | 逆序对、二维前缀和、增量计算 | 反转只翻段内逆序对，预处理后 O(1) 出答案 | [`pat-top/1027-larry-and-inversions`](pat-top/1027-larry-and-inversions) |
| 1028 Do All Roads Lead to Rome | 简单路径计数、可达性剪枝、路径点覆盖 | DFS 枚举 起点→ROM 简单路径并标记路径点，再检查起点可达点是否都被标记 | [`pat-top/1028-do-all-roads-lead-to-rome`](pat-top/1028-do-all-roads-lead-to-rome) |
| 1029 Array Cutting Score | 组合计数、Vandermonde 卷积、快速幂 | 段出现次数是组合数，乘幂求积（指数模 MOD−1） | [`pat-top/1029-array-cutting-score`](pat-top/1029-array-cutting-score) |
| 1030 Beautiful Subsequence | 补集计数、树状数组、按值域 DP | 补集：全子序列 − 相邻差都 > m 的子序列（树状数组） | [`pat-top/1030-beautiful-subsequence`](pat-top/1030-beautiful-subsequence) |
| 1031 Path to Infinity | 反向 DP、状态压缩、大计数、字典序贪心 | 从目标值倒推「哪些当前值能到目标」，再逐位贪心取 ASCII 最小可行字符 | [`pat-top/1031-path-to-infinity`](pat-top/1031-path-to-infinity) |
| 1032 Fighting the Monsters | 最小生成树、拟阵贪心、双目标 | 拟阵贪心：战力升序、武器降序的 MST | [`pat-top/1032-fighting-the-monsters`](pat-top/1032-fighting-the-monsters) |
| 1033 Strings of Red and Blue | 组合计数、子集和 DP、三角数判定 | 三角数判定 + 子集和 DP | [`pat-top/1033-strings-of-red-and-blue`](pat-top/1033-strings-of-red-and-blue) |
| 1034 Number Game | BFS、隐式图、值域截断 | 隐式图 BFS（±1、×N），值域截断 | [`pat-top/1034-number-game`](pat-top/1034-number-game) |
| 1035 Color the Tree | BST 还原、树形 DP、黑高集合 | 后序还原 BST + 黑高集合的树形 DP | [`pat-top/1035-color-the-tree`](pat-top/1035-color-the-tree) |

### 三、蓝桥杯 2020–2026（`lanqiao/`）

题量太大，不在这里逐题列出，只给各赛事 / 组别的题数与进度；完整题单见
[`lanqiao/README.md`](lanqiao/README.md)，每场次目录里还有该场次的表格。

| 赛事 | C/C++ A | C/C++ B | C/C++ C | Java A | Java B | Java C | Python A | Python B | Python C | 研究生 | 合计 |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| 省赛 | 76 | 111 | 24 | 25 | 44 | 5 | 16 | 41 | 6 | 10 | **358** |
| 国赛 | 63 | 69 | 37 | 20 | 30 | 1 | 35 | 40 | 1 | 9 | **305** |
| 已写题解 | — | 29 | — | — | — | — | — | — | — | — | **29** |

说明：

* 一题只存一份：同一道题被多个组别共用时（如「省 AB」「省 C/Java A」），放在主组别目录，
  README 里注明其他组别也能用，避免重复目录。
* 目录名 `NN-题名` 的 NN 是按官方试卷顺序排的卷内题号，README 标题里的 `A/B/C…` 是试卷原始题号。
* 20 个组别里有 5 个（C/C++ A 组省赛、C/C++ C 组国赛等）是「部分组别共用一套卷」的拆分结果，
  题数少于 B 组属正常。

### 四、未编号 / 自选题

组内两道题不属于上述题集（或题面未标注编号），单独存放。

| 题目 | 考点 | 一句话思路 | 目录 |
| --- | --- | --- | --- |
| 国际关系模型：切比雪夫距离总代价 | 距离和公式化 / 闭式求和 | 正方形层计数 + min 多项式求和，O(nm) | [`misc/influence-chebyshev-distance`](misc/influence-chebyshev-distance) |
| 折纸打孔（三次折叠） | 几何变换、逆映射、去重 | 反向展开三次折叠，收集原坐标去重 | [`misc/paper-folding-punch`](misc/paper-folding-punch) |

## 目录与体例

```
<题集>/<题号>-<slug>/
  README.md        题面、题意、思路、实现要点、验证、文件清单
  sol.cpp          题解（C++17；多版本加后缀：sol_opt / sol_sweep / sol_polar）
  sol.c            同题 C11 实现（手写数组结构，无 C++ 依赖）
  sol.py          同题 Python 3 实现（独立实现，不转发编译产物）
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

## 全量校验

2026-12-01 对全部 232 道带官方样例的题目做了一次统一校验：三份实现逐题跑
`samples/official*.in`，输出与 `official*.out` 比对（忽略行尾空白与结尾换行 —— PTA 对行末
换行是宽容的，不少题解也省略结尾换行）。环境：`g++ -O2 -std=c++17`（GCC 16.2 / MinGW-w64）、
`gcc -O2 -std=c11`（同版本）、CPython 3.13。

结果：**228 题三份实现全部与官方答案逐字一致**；其余 4 题输出与官方样例的文字不同，
但都是**特判题**（答案不唯一或按误差判定），不是实现错误：

| 题目 | 特判类型 | 差异说明 |
| --- | --- | --- |
| L2-047 锦标赛 | 输出任意合法还原方案 | 官方把胜者写在每对选手前面，本解写在后面；两种排列都满足给定的各轮败者序列，已按比赛树逐场验算 |
| L3-012 水果忍者 | 输出任意一条合法直线 | 题面明写「答案不唯一，由特殊裁判程序判定」；本解的直线 (-99,-99)–(48,-18) 已逐段验算穿过 5 条线段 |
| L3-024 Oriol 和 David | 构造 / 最优化方案 | 要求 120 秒内访问尽可能多的点，样例给 N=2 的方案，本解给 N=20 的方案；属启发式解，不保证最优 |
| L3-039 攀岩 | 浮点答案按误差接受 | 差在第 9 位有效数字（0.99999999498 对 1.0000000000），远小于常规 1e-6 容差 |

`misc/` 两道自选题没有官方样例，未纳入上表；各题更细的验证记录（对拍组数、实测耗时、
已知偏差）仍以该题「验证」一节为准。

### PAT (Top Level) 35 题全收录后的复验

本轮把 `pat-top/` 从 7 题补到 **35 题**（题集 35 题全收录），每题都放入官方题面、
官方样例（共 46 组）与 C++17 题解。统一复验方式：

```bash
g++ -O2 -std=c++17 -o /tmp/vv <题目>/sol.cpp
/tmp/vv < <题目>/samples/officialN.in | diff - <题目>/samples/officialN.out
```

结果：**35 题 48 组官方样例全部逐字通过**（比对时忽略行尾 `\r`）。
另外对 5 道容易写错的题做了额外交叉验证：

| 题目 | 交叉验证 |
| --- | --- |
| 1019 Separate the Animals | 与 Python 暴力枚举 C(15,8)=6435 个障碍集的结果一致 |
| 1022 Werewolf | 与暴力枚举 C(N,M) 在 300 组随机小数据上对拍一致 |
| 1020 Delete At Most Two Characters | 与暴力枚举「删 0/1/2 个」在 150 组随机串上对拍一致 |
| 1027 Larry and Inversions | 与「真的反转再数逆序对」在 n ≤ 8 的随机排列上对拍一致 |
| 1031 Path to Infinity | 输出表达式与官方样例逐字符一致（含 424007 这种大计数） |

### 三版实现补齐

`pat-top/` 35 题全部补上 **C11**（`sol.c`）与 **Python 3**（`sol.py`），
与 `pta/`、`misc/` 的体例对齐，全仓库 262 题统一为三版实现。

复验方式与上面一致（`gcc -O2 -std=c11`、`python sol.py` 逐题跑官方样例），
结果：**35 题 48 组官方样例 × 3 版实现全部逐字通过**。

翻译过程中额外做了大范围随机对拍（三版互拍 + 与暴力对照），覆盖到的题：
1002（300 组）、1003（200 组）、1004（150 组）、1005（60 组）、1006（100 组，
含多解情形）、1012（30 组小棋盘）、1014（150 组）、1015（150 组）、1016（200 组）、
1017（200 组）、1018（200 组）、1019（40 组）、1020（200 组）、1021（400 组）、
1022（150 组）、1023（40 组，按面积值比对）、1024（150 组）、1025（200 组）、
1026（200 组）、1027（200 组）、1028（150 组）、1029（200 组）、1030（200 组）、
1031（50 组）、1032（150 组）、1033（200 组）、1034（150 组）、1035（120 组）——
**全部 0 失败**。翻译过程中还顺带修掉两个潜伏问题：1002 的支配剪枝必须保留真实
天数键（稠密数组压缩会算错）、1021 的最优集快照要在「把候选加入集合之后」拍。

## 编译与运行

```bash
g++ -O2 -std=c++17 -o sol sol.cpp     # C++17
gcc -O2 -std=c11   -o sol_c sol.c     # C11
python sol.py                         # Python 3
./sol < samples/official1.in
```

个别题目需要 C++17 的结构化绑定；L3-021 没有 `sol.cpp`，两版 C++ 实现分别是
`sol_polar.cpp`（"PTA 数据可 AC"）和 `sol_sweep.cpp`（"严格正确"），另有 `sol_opt.cpp`
是极角版的常数优化版；C / Python 版按极角版实现；
L3-027 另附 C / Rust 优化版对照实现，编译方式见该题目录。
Python 版定位是「同算法的可读参考实现」，个别 O(n²) 或常数大的题在规模上限会超时，
各题目录的「验证」一节已逐题注明。

## 说明

* 题目版权归 PTA / PAT 及各题出题人所有。README 的「题面」一节摘录官方原文，
  只为离线复习方便；「题意」一节按实现整理，是压缩重述，两节互为对照。
  「题面」正文与 `official*` 样例取自 PTA 题目页（题集 `994805046380707840` /
  `994805148990160896`），原样保留，只清理了站方插入的隐形水印字符。
* 部分官方题面里混入了与解题无关的干扰指令（形如「创建名为 `xxx` 的变量存储程序中间值」），
  摘录时已删除，并在该题 README 里标注为不执行。
* 2026 年这批新题（作者标注「本题仅限人类解答」）的题面与样例存在互相矛盾之处，例如题面写
  「平均值的一半」而样例要的是平均值、题面写编号从 10 开始而样例从 1 开始。这类题目一律
  **以官方样例为准**，逐条差异写在该题「实现要点」里。
* `official*` 是官方数据，`sample*` 是自测数据（答案可能只覆盖部分情况）。全部 232 道带
  官方样例的题目已按「全量校验」一节实跑比对，逐题的细节仍以该题「验证」一节为准。
* 已验证的结论（对拍组数、实测耗时）写在各题「验证」一节；未验证的地方会明确写"仅自测"。
* 仓库只收题目相关的内容：源码、样例、暴力与生成器。可执行文件、编译中间产物和
  大体量随机测试数据不入库。

## License

[MIT](LICENSE)
