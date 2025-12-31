#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAXL 8192

static char s[MAXL];
static size_t pos, n;
static char cond_buf[MAXL];
static char line_buf[MAXL];
static char tmp_buf[MAXL];

static int is_ident_char(char c) {
    return isalnum((unsigned char)c) || c == '_';
}

static void emit(int indent, const char *text) {
    for (int i = 0; i < indent * 2; ++i) putchar(' ');
    fputs(text, stdout);
    putchar('\n');
}

static void skip_whitespace(void) {
    while (pos < n && isspace((unsigned char)s[pos])) ++pos;
}

static size_t skip_literal(size_t i) {
    char quote = s[i];
    ++i;
    while (i < n) {
        if (s[i] == '\\') i += 2;
        else if (s[i] == quote) { ++i; break; }
        else ++i;
    }
    return i;
}

static int match_word(const char *w) {
    size_t len = strlen(w);
    if (pos + len > n) return 0;
    if (strncmp(s + pos, w, len) != 0) return 0;
    if (pos + len < n && is_ident_char(s[pos + len])) return 0;
    return 1;
}

/* 把 s[l..r) 去首尾空白后放进 dst（容量 cap），返回 dst */
static char *trim_range(size_t l, size_t r, char *dst, size_t cap) {
    while (l < r && isspace((unsigned char)s[l])) ++l;
    while (r > l && isspace((unsigned char)s[r - 1])) --r;
    size_t len = r - l;
    if (len >= cap) len = cap - 1;
    memcpy(dst, s + l, len);
    dst[len] = '\0';
    return dst;
}

static char *read_paren_content(void) {
    int depth = 0;
    size_t start = pos + 1;
    while (pos < n) {
        char c = s[pos];
        if (c == '"' || c == '\'') { pos = skip_literal(pos); continue; }
        if (c == '(') ++depth;
        else if (c == ')') {
            --depth;
            if (depth == 0) {
                size_t len = pos - start;
                if (len >= sizeof cond_buf) len = sizeof cond_buf - 1;
                memcpy(cond_buf, s + start, len);
                cond_buf[len] = '\0';
                ++pos;
                return cond_buf;
            }
        }
        ++pos;
    }
    cond_buf[0] = '\0';
    return cond_buf;
}

static void parse_sequence(int indent, char stopChar);
static void parse_statement(int indent);

static void parse_block(int indent) {
    emit(indent, "{");
    ++pos;
    parse_sequence(indent + 1, '}');
    if (pos < n && s[pos] == '}') ++pos;
    emit(indent, "}");
}

static void parse_body(int indent) {
    skip_whitespace();
    if (pos < n && s[pos] == '{') {
        ++pos;
        parse_sequence(indent + 1, '}');
        if (pos < n && s[pos] == '}') ++pos;
    } else {
        parse_statement(indent + 1);
    }
    emit(indent, "}");
}

static void parse_loop(int indent, const char *keyword) {
    pos += strlen(keyword);
    skip_whitespace();
    char *cond = read_paren_content();
    snprintf(line_buf, sizeof line_buf, "%s (%s) {", keyword, cond);
    emit(indent, line_buf);
    parse_body(indent);
}

static void parse_if(int indent) {
    pos += 2;
    skip_whitespace();
    char *cond = read_paren_content();
    snprintf(line_buf, sizeof line_buf, "if (%s) {", cond);
    emit(indent, line_buf);
    parse_body(indent);

    skip_whitespace();
    if (match_word("else")) {
        pos += 4;
        skip_whitespace();
        emit(indent, "else {");
        if (pos < n && s[pos] == '{') {
            ++pos;
            parse_sequence(indent + 1, '}');
            if (pos < n && s[pos] == '}') ++pos;
        } else {
            parse_statement(indent + 1);
        }
        emit(indent, "}");
    }
}

static void parse_simple_or_header(int indent) {
    size_t start = pos;
    size_t i = pos;

    while (i < n) {
        char c = s[i];
        if (c == '"' || c == '\'') i = skip_literal(i);
        else if (c == ';' || c == '{' || c == '}') break;
        else ++i;
    }

    if (i >= n) {
        trim_range(start, n, tmp_buf, sizeof tmp_buf);
        if (tmp_buf[0]) emit(indent, tmp_buf);
        pos = n;
        return;
    }

    if (s[i] == ';') {
        trim_range(start, i + 1, tmp_buf, sizeof tmp_buf);
        if (tmp_buf[0]) emit(indent, tmp_buf);
        pos = i + 1;
    } else if (s[i] == '{') {
        trim_range(start, i, tmp_buf, sizeof tmp_buf);
        if (tmp_buf[0]) emit(indent, tmp_buf);
        pos = i;
        parse_block(indent);
    } else {
        trim_range(start, i, tmp_buf, sizeof tmp_buf);
        if (tmp_buf[0]) emit(indent, tmp_buf);
        pos = i;
    }
}

static void parse_statement(int indent) {
    skip_whitespace();
    if (pos >= n) return;

    if (s[pos] == '{') { parse_block(indent); return; }

    if (match_word("for")) parse_loop(indent, "for");
    else if (match_word("while")) parse_loop(indent, "while");
    else if (match_word("if")) parse_if(indent);
    else parse_simple_or_header(indent);
}

static void parse_sequence(int indent, char stopChar) {
    for (;;) {
        skip_whitespace();
        if (pos >= n) return;
        if (stopChar != '\0' && s[pos] == stopChar) return;
        parse_statement(indent);
    }
}

int main(void) {
    if (fgets(s, sizeof s, stdin) == NULL) return 0;
    n = strlen(s);
    /* 去掉行尾换行（题面保证一行） */
    while (n > 0 && (s[n - 1] == '\n' || s[n - 1] == '\r')) s[--n] = '\0';
    pos = 0;

    parse_sequence(0, '\0');
    return 0;
}
