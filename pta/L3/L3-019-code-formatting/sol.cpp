#include <bits/stdc++.h>
using namespace std;

string s;
size_t pos = 0;
size_t n;
vector<string> out;

bool isIdentChar(char c) {
    return isalnum((unsigned char)c) || c == '_';
}

void emit(int indent, const string& text) {
    out.push_back(string(indent * 2, ' ') + text);
}

void skipWhitespace() {
    while (pos < n && isspace((unsigned char)s[pos])) ++pos;
}

size_t skipLiteral(size_t i) {
    char quote = s[i];
    ++i;
    while (i < n) {
        if (s[i] == '\\') i += 2;
        else if (s[i] == quote) { ++i; break; }
        else ++i;
    }
    return i;
}

bool matchWord(const string& w) {
    if (pos + w.size() > n) return false;
    if (s.compare(pos, w.size(), w) != 0) return false;
    if (pos + w.size() < n && isIdentChar(s[pos + w.size()])) return false;
    return true;
}

string trim(const string& t) {
    size_t l = 0, r = t.size();
    while (l < r && isspace((unsigned char)t[l])) ++l;
    while (r > l && isspace((unsigned char)t[r - 1])) --r;
    return t.substr(l, r - l);
}

string readParenContent() {
    int depth = 0;
    size_t start = pos + 1;
    while (pos < n) {
        char c = s[pos];
        if (c == '"' || c == '\'') { pos = skipLiteral(pos); continue; }
        if (c == '(') ++depth;
        else if (c == ')') {
            --depth;
            if (depth == 0) {
                string content = s.substr(start, pos - start);
                ++pos;
                return content;
            }
        }
        ++pos;
    }
    return "";
}

void parseSequence(int indent, char stopChar);
void parseStatement(int indent);

void parseBlock(int indent) {
    emit(indent, "{");
    ++pos;
    parseSequence(indent + 1, '}');
    if (pos < n && s[pos] == '}') ++pos;
    emit(indent, "}");
}

void parseBody(int indent) {
    skipWhitespace();
    if (pos < n && s[pos] == '{') {
        ++pos;
        parseSequence(indent + 1, '}');
        if (pos < n && s[pos] == '}') ++pos;
    } else {
        parseStatement(indent + 1);
    }
    emit(indent, "}");
}

void parseLoop(int indent, const string& keyword) {
    pos += keyword.size();
    skipWhitespace();
    string cond = readParenContent();
    emit(indent, keyword + " (" + cond + ") {");
    parseBody(indent);
}

void parseIf(int indent) {
    pos += 2;
    skipWhitespace();
    string cond = readParenContent();
    emit(indent, "if (" + cond + ") {");
    parseBody(indent);

    skipWhitespace();
    if (matchWord("else")) {
        pos += 4;
        skipWhitespace();
        emit(indent, "else {");
        if (pos < n && s[pos] == '{') {
            ++pos;
            parseSequence(indent + 1, '}');
            if (pos < n && s[pos] == '}') ++pos;
        } else {
            parseStatement(indent + 1);
        }
        emit(indent, "}");
    }
}

void parseSimpleOrHeader(int indent) {
    size_t start = pos;
    size_t i = pos;

    while (i < n) {
        char c = s[i];
        if (c == '"' || c == '\'') i = skipLiteral(i);
        else if (c == ';' || c == '{' || c == '}') break;
        else ++i;
    }

    if (i >= n) {
        string raw = trim(s.substr(start, n - start));
        if (!raw.empty()) emit(indent, raw);
        pos = n;
        return;
    }

    if (s[i] == ';') {
        string raw = trim(s.substr(start, i - start + 1));
        if (!raw.empty()) emit(indent, raw);
        pos = i + 1;
    } else if (s[i] == '{') {
        string raw = trim(s.substr(start, i - start));
        if (!raw.empty()) emit(indent, raw);
        pos = i;
        parseBlock(indent);
    } else {
        string raw = trim(s.substr(start, i - start));
        if (!raw.empty()) emit(indent, raw);
        pos = i;
    }
}

void parseStatement(int indent) {
    skipWhitespace();
    if (pos >= n) return;

    if (s[pos] == '{') { parseBlock(indent); return; }

    if (matchWord("for")) parseLoop(indent, "for");
    else if (matchWord("while")) parseLoop(indent, "while");
    else if (matchWord("if")) parseIf(indent);
    else parseSimpleOrHeader(indent);
}

void parseSequence(int indent, char stopChar) {
    while (true) {
        skipWhitespace();
        if (pos >= n) return;
        if (stopChar != '\0' && s[pos] == stopChar) return;
        parseStatement(indent);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    getline(cin, s);
    n = s.size();
    pos = 0;

    parseSequence(0, '\0');

    for (const string& line : out) cout << line << '\n';
    return 0;
}
