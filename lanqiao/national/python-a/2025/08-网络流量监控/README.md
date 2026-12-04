# H · 网络流量监控
> 2025 国赛 Python A 组 · 编程 · ★★★★ · 洛谷 [P12875](https://www.luogu.com.cn/problem/P12875)
> 验证：官方样例 1/1 通过

## 题面

> 官方题面取自蓝桥云课 [《第十六届蓝桥杯大赛软件赛国赛Python 大学 A 组》第 8 题（H 题）](https://www.lanqiao.cn/paper/7594/problem/21218/)，原文照录。

#### 问题描述

网络安全团队需要开发一个系统来监控和检测恶意网络流量。他们收集了一系列已知的恶意请求路径模式，每个模式都有一个对应的风险等级。你的任务是实现一个算法，检测给定的网络请求路径是否匹配这些模式，并返回匹配模式中最高的风险等级。下面是恶意请求路径的相关描述：

##### 路径格式

- 路径由斜杠（/）分隔的若干段组成，如 `/api/users/profile`。
- 路径总是以斜杠（/）开头。
- 路径中的每一段可以是由小写英文字母和数字组成的非空字符串。当路径为路径模式时，路径中的一段还可以是通配符 `*` 或 `**`。

##### 通配符规则

- 通配符包括单通配符（`*`）和双通配符（`**`），只能是路径模式中的完整一段。一个路径中最多有一段通配符，不能出现两个单通配符，不能出现两个双通配符，也不能同时出现单通配符和双通配符。
- 单通配符（`*`）用于匹配路径中的任意一段。
    - 例如：`/api/*/delete` 可以匹配 `/api/users/delete` 或 `/api/files/delete`，但不能匹配 `/api/admin/users/delete`。
- 双通配符（`**`）用于匹配路径中的零段或连续多段。
    - 例如：`/api/admin/**` 可以匹配 `/api/admin`、`/api/admin/users` 或 `/api/admin/users/profile`。
    - 例如：`/static/**/execute` 可以匹配 `/static/execute`、
    `/static/js/execute` 或 `/static/css/js/execute`。

##### 风险评估

- 每个恶意路径模式都有一个风险等级。
- 如果一个请求同时匹配多个模式，返回风险等级最高的。
- 如果不匹配任何模式，返回 `SAFE`。

你需要实现一个算法，给定恶意请求路径模式集合和一系列网络请求路径，判断每个网络请求是否触发警报，并且返回触发的最高风险等级。

#### 输入格式

输入的第一行包含一个正整数 $n$ ，表示恶意路径模式的数量

接下来 $n$ 行，每行包含一个整数 $l_i$ 和一个字符串 $p_i$ ，用一个空格分隔，表示一个恶意请求路径模式，$l_i$ 表示风险等级，$p_i$ 表示路径模式。

接下来一行包含一个整数 $m$ ，表示要检测的网络请求数量。

接下来 $m$ 行，每行包含一个字符串 $q_i$ ，表示一个网络请求路径。

#### 输出格式

对于每个网络请求路径，输出一行，包含检测结果。如果触发警报，输出 `ALERT: [风险等级]`；如果没有触发警报，输出 `SAFE`。

#### 样例输入

```
5
80 /api/admin/**
60 /api/*/delete
75 /*/config/system
90 /api/users/*/password
50 /static/**/execute
8
/api/users/profile
/api/admin/users
/api/config/delete
/dev/config/system
/static/js/execute
/api/users/123/password
/static/css/js/execute
/api/admin
```

#### 样例输出

```
SAFE
ALERT: 80
ALERT: 60
ALERT: 75
ALERT: 50
ALERT: 90
ALERT: 50
ALERT: 80
```

#### 样例说明

1. `/api/users/profile` - 不匹配任何模式，所以是 SAFE。
2. `/api/admin/users` - 匹配 `/api/admin/**`，风险等级 80。
3. `/api/config/delete` - 匹配 `/api/*/delete`，其中 `*` 匹配 `config`，风险等级 60。
4. `/dev/config/system` - 匹配 `/*/config/system`，其中 `*` 匹配 `dev`，风险等级 75。
5. `/static/js/execute` - 匹配 `/static/**/execute`，其中 `**` 匹配 `js`，风险等级 50。
6. `/api/users/123/password` - 匹配 /`api/users/*/password`，其中 `*` 匹配 `123`，风险等级 90。
7. `/static/css/js/execute` - 匹配 `/static/**/execute`，其中 `**` 匹配 `css/js`，风险等级 50。
8. `/api/admin` - 匹配 `/api/admin/**`，其中 `**` 匹配空（0 个段），风险等级 80。

#### 评测用例规模与约定

对于 $20$% 的评测用例，$1 \leq n \leq 10, 1 \leq m \leq 10$；

对于 $40$% 的评测用例，$1 \leq n \leq 100, 1 \leq m \leq 100$；

对于 $60$% 的评测用例，$1 \leq n \leq 1000, 1 \leq m \leq 1000$；

对于所有评测用例，$1 \leq n \leq 10,000$，$1 \leq m \leq 1000$，$1 \leq l_i \leq 50000$，$1 \leq |p_i| \leq 50$，$1 \leq |q_i| \leq 50$。

## 思路

把模式串与请求路径都按 `/` 切成分段数组，逐条模式匹配：

- 无通配符：段数与每一段都必须相等。
- 单通配符 `*`：段数相等，通配位置放过，其余段逐段相等。
- 双通配符 `**`：前缀逐段相等，后缀逐段相等，`**` 本身匹配零段或连续多段。

一个请求可能命中多条模式，取其中最高风险等级；全部未命中输出 `SAFE`。复杂度 $O(n\cdot m\cdot\text{段长})$，$n\le 10^4$、$m\le 10^3$ 可过。

## 实现要点

- `match(pat, query)`：先定位模式中第一个 `*` / `**` 的位置，再按通配类型分支判断。
- `**` 分支要求请求段数不少于前缀加后缀长度，前缀对齐开头、后缀对齐结尾。
- 主流程逐条模式扫描请求，维护最大命中等级；输出 `ALERT: 等级` 或 `SAFE`。

## 坑点

- `**` 可以匹配零段，如 `/api/admin/**` 也匹配 `/api/admin` 本身。
- 题意保证一个模式至多一段通配符，实现按第一个通配符位置处理即可。
- 路径以 `/` 开头，`split('/')` 后首尾均为空串，前后缀比较时要保留这一空串，不能丢弃。
- 风险等级只取最大值，不要把多个命中的等级相加。

## 验证

运行 `python .tmp_lanqiao/check_py.py lanqiao/national/python-a/2025`，`08-网络流量监控` 的 `official1.in` 共 8 条请求，输出与官方样例逐条一致（`SAFE`、`ALERT: 80`、`ALERT: 60`、`ALERT: 75`、`ALERT: 50`、`ALERT: 90`、`ALERT: 50`、`ALERT: 80`），1/1 通过。

## 文件

- `sol.py`
- `samples/official1.in` / `.out`

## 多语言实测

- 本目录语言（Python3）：未复测（本轮验证暂停）
- 同题 C++：100% 通过（同题 C++ 实测结论，见「OJ 实测」）
- 同一道题在不同语言场次各存一份本语言实现，语言间结论独立实测；未满分的语言以本段为准。
