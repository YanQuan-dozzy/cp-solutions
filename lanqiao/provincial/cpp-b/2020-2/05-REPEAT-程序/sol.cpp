// 蓝桥杯 2020 省赛 B 组（第一场）D · REPEAT 程序
//
// 题意：附件 prog.txt 是一段用缩进表达循环体的伪代码：
//     REPEAT k:      下一行起，缩进更深的连续若干行属于这个循环，重复 k 次
//     A=A+x          把 A 加上 x
//   求程序执行完毕后 A 的值。
//
// 做法：不需要真的模拟 k 次。用「乘数栈」的思想递归求值：
//   每个 REPEAT 把当前乘数乘以 k，循环体内每条 A=A+x 贡献 x * 当前乘数。
//   由于缩进定义了嵌套结构，直接把行序列按缩进递归即可。
//
// 用法：把 prog.txt 从标准输入喂进来，输出 A 的最终值。
//   ./sol < prog.txt
//
// 注意：官方附件 prog.txt 是考试时随卷下发的，洛谷题面未收录，仓库里没有原件。
// 下面 samples/sample1.in 是题面中给出的示例片段，正确答案 403，可用于验证解析逻辑。
// 完整附件跑出的官方答案为 241830。
#include <bits/stdc++.h>
using namespace std;

struct Line {
    int indent;        // 前导空格数
    bool isRepeat;     // 是否为 REPEAT 行
    long long v;       // REPEAT 的次数，或 A=A+x 里的 x
};

static vector<Line> lines;

// 处理所有缩进 >= minIndent 的连续行，返回值是这些行对 A 的总贡献
static long long eval(int &idx, int minIndent, long long mult) {
    long long sum = 0;
    while (idx < (int)lines.size() && lines[idx].indent >= minIndent) {
        if (lines[idx].isRepeat) {
            int ind = lines[idx].indent;
            long long k = lines[idx].v;
            ++idx;
            sum += eval(idx, ind + 1, mult * k);   // 循环体 = 缩进更深的行
        } else {
            sum += lines[idx].v * mult;
            ++idx;
        }
    }
    return sum;
}

int main() {
    string s;
    while (getline(cin, s)) {
        if (s.empty()) continue;
        size_t p = s.find_first_not_of(" \t");
        if (p == string::npos) continue;           // 纯空白行

        Line ln;
        ln.indent = (int)p;
        string body = s.substr(p);

        if (body.rfind("REPEAT", 0) == 0) {
            size_t q = body.find_first_of("0123456789");
            ln.isRepeat = true;
            ln.v = stoll(body.substr(q));
        } else {
            // 形如 A=A+4 / A = A + 4，取最后一个 '+' 之后的数字
            size_t q = body.rfind('+');
            ln.isRepeat = false;
            ln.v = stoll(body.substr(q + 1));
        }
        lines.push_back(ln);
    }

    int idx = 0;
    printf("%lld\n", eval(idx, 0, 1));
    return 0;
}
