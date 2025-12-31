// L3-019 代码排版 —— 深度优化版
//
// 与 sol.cpp 完全等价（同样的递归下降结构、同样的输出字节），只把「建 string 再拼接」
// 换成「直接往定长输出缓冲里 memcpy」：
//   * 基线每输出一行要 new 一个 indent*2 个空格的 string、再拼 2~3 个临时 string，
//     33 行输出 ≈ 100 次堆分配；这里零分配；
//   * 行的内容直接从输入串的区间 memcpy（条件、普通语句都保留原有字节，与原 substr 一致），
//     只对普通语句做区间版 trim；
//   * 输出一次 fwrite。
// 输入只取第一行（与 getline 一致，并像文本模式那样去掉行尾 \r）。

#include <cstdio>
#include <cstring>
#include <cctype>

namespace {

const size_t MAXIN = 1u << 20;

char in[MAXIN];        // 输入
size_t n = 0;          // 第一行长度
size_t pos = 0;        // 扫描位置
char out[MAXIN];       // 输出缓冲
size_t olen = 0;

inline void putMem(const char *p, size_t k) { memcpy(out + olen, p, k); olen += k; }
inline void putLit(const char *p) { size_t k = strlen(p); memcpy(out + olen, p, k); olen += k; }
inline void putCh(char c) { out[olen++] = c; }
inline void putIndent(int ind) {
    size_t k = (size_t)ind * 2;
    memset(out + olen, ' ', k);
    olen += k;
}

inline void emitSpan(int ind, size_t l, size_t r) {  // indent + in[l,r) + '\n'
    putIndent(ind);
    putMem(in + l, r - l);
    putCh('\n');
}

inline void emitTrimmed(int ind, size_t l, size_t r) {  // 区间版 trim，空则不出行
    while (l < r && isspace((unsigned char)in[l])) ++l;
    while (r > l && isspace((unsigned char)in[r - 1])) --r;
    if (l < r) emitSpan(ind, l, r);
}

inline bool isIdentChar(char c) {
    return (c >= '0' && c <= '9') || (c >= 'a' && c <= 'z') ||
           (c >= 'A' && c <= 'Z') || c == '_';
}

inline void skipWhitespace() {
    while (pos < n) {
        char c = in[pos];
        if (c == ' ' || c == '\n' || c == '\t' || c == '\r' || c == '\v' || c == '\f') ++pos;
        else break;
    }
}

// 跳过字符串 / 字符常量（含转义），返回结束位置
inline size_t skipLiteral(size_t i) {
    char quote = in[i];
    ++i;
    while (i < n) {
        if (in[i] == '\\') i += 2;
        else if (in[i] == quote) { ++i; break; }
        else ++i;
    }
    return i;
}

inline bool matchWord(const char *w, size_t k) {
    if (pos + k > n) return false;
    if (memcmp(in + pos, w, k) != 0) return false;
    if (pos + k < n && isIdentChar(in[pos + k])) return false;
    return true;
}

size_t condL = 0, condR = 0;  // 最近一次括号内容在原串中的区间

// 读括号内条件；未闭合时退化为空区间（与原实现返回空串一致）
void readParenContent() {
    int depth = 0;
    size_t start = pos + 1;
    while (pos < n) {
        char c = in[pos];
        if (c == '"' || c == '\'') { pos = skipLiteral(pos); continue; }
        if (c == '(') ++depth;
        else if (c == ')') {
            --depth;
            if (depth == 0) { condL = start; condR = pos; ++pos; return; }
        }
        ++pos;
    }
    condL = condR = pos;
}

void parseSequence(int indent, char stopChar);
void parseStatement(int indent);

void parseBlock(int indent) {
    putIndent(indent); putLit("{\n");
    ++pos;
    parseSequence(indent + 1, '}');
    if (pos < n && in[pos] == '}') ++pos;
    putIndent(indent); putLit("}\n");
}

void parseBody(int indent) {
    skipWhitespace();
    if (pos < n && in[pos] == '{') {
        ++pos;
        parseSequence(indent + 1, '}');
        if (pos < n && in[pos] == '}') ++pos;
    } else {
        parseStatement(indent + 1);
    }
    putIndent(indent); putLit("}\n");
}

void parseLoop(int indent, const char *kw, size_t kwLen) {
    pos += kwLen;
    skipWhitespace();
    readParenContent();
    putIndent(indent); putMem(kw, kwLen); putLit(" (");
    putMem(in + condL, condR - condL); putLit(") {\n");
    parseBody(indent);
}

void parseIf(int indent) {
    pos += 2;
    skipWhitespace();
    readParenContent();
    putIndent(indent); putLit("if ("); putMem(in + condL, condR - condL); putLit(") {\n");
    parseBody(indent);

    skipWhitespace();
    if (matchWord("else", 4)) {
        pos += 4;
        skipWhitespace();
        putIndent(indent); putLit("else {\n");
        if (pos < n && in[pos] == '{') {
            ++pos;
            parseSequence(indent + 1, '}');
            if (pos < n && in[pos] == '}') ++pos;
        } else {
            parseStatement(indent + 1);
        }
        putIndent(indent); putLit("}\n");
    }
}

void parseSimpleOrHeader(int indent) {
    size_t start = pos;
    size_t i = pos;

    while (i < n) {
        char c = in[i];
        if (c == '"' || c == '\'') i = skipLiteral(i);
        else if (c == ';' || c == '{' || c == '}') break;
        else ++i;
    }

    if (i >= n) {
        emitTrimmed(indent, start, n);
        pos = n;
        return;
    }

    if (in[i] == ';') {
        emitTrimmed(indent, start, i + 1);
        pos = i + 1;
    } else if (in[i] == '{') {
        emitTrimmed(indent, start, i);
        pos = i;
        parseBlock(indent);
    } else {
        emitTrimmed(indent, start, i);
        pos = i;
    }
}

void parseStatement(int indent) {
    skipWhitespace();
    if (pos >= n) return;

    if (in[pos] == '{') { parseBlock(indent); return; }

    if (matchWord("for", 3)) parseLoop(indent, "for", 3);
    else if (matchWord("while", 5)) parseLoop(indent, "while", 5);
    else if (matchWord("if", 2)) parseIf(indent);
    else parseSimpleOrHeader(indent);
}

void parseSequence(int indent, char stopChar) {
    while (true) {
        skipWhitespace();
        if (pos >= n) return;
        if (stopChar != '\0' && in[pos] == stopChar) return;
        parseStatement(indent);
    }
}

}  // namespace

int main() {
    size_t len = fread(in, 1, sizeof(in), stdin);
    n = 0;
    while (n < len && in[n] != '\n') ++n;          // 只取第一行
    if (n > 0 && in[n - 1] == '\r') --n;           // 文本模式的 CRLF 折成 LF

    parseSequence(0, '\0');

    if (olen) fwrite(out, 1, olen, stdout);
    return 0;
}
