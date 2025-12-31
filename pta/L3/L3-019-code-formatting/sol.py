import sys

s = ""
n = 0
pos = 0
out = []


def is_ident_char(c):
    return c.isalnum() or c == "_"


def emit(indent, text):
    out.append("  " * indent + text)


def skip_whitespace():
    global pos
    while pos < n and s[pos].isspace():
        pos += 1


def skip_literal(i):
    quote = s[i]
    i += 1
    while i < n:
        if s[i] == "\\":
            i += 2
        elif s[i] == quote:
            i += 1
            break
        else:
            i += 1
    return i


def match_word(w):
    if pos + len(w) > n:
        return False
    if s[pos:pos + len(w)] != w:
        return False
    if pos + len(w) < n and is_ident_char(s[pos + len(w)]):
        return False
    return True


def read_paren_content():
    global pos
    depth = 0
    start = pos + 1
    while pos < n:
        c = s[pos]
        if c == '"' or c == "'":
            pos = skip_literal(pos)
            continue
        if c == "(":
            depth += 1
        elif c == ")":
            depth -= 1
            if depth == 0:
                content = s[start:pos]
                pos += 1
                return content
        pos += 1
    return ""


def parse_block(indent):
    global pos
    emit(indent, "{")
    pos += 1
    parse_sequence(indent + 1, "}")
    if pos < n and s[pos] == "}":
        pos += 1
    emit(indent, "}")


def parse_body(indent):
    global pos
    skip_whitespace()
    if pos < n and s[pos] == "{":
        pos += 1
        parse_sequence(indent + 1, "}")
        if pos < n and s[pos] == "}":
            pos += 1
    else:
        parse_statement(indent + 1)
    emit(indent, "}")


def parse_loop(indent, keyword):
    global pos
    pos += len(keyword)
    skip_whitespace()
    cond = read_paren_content()
    emit(indent, keyword + " (" + cond + ") {")
    parse_body(indent)


def parse_if(indent):
    global pos
    pos += 2
    skip_whitespace()
    cond = read_paren_content()
    emit(indent, "if (" + cond + ") {")
    parse_body(indent)

    skip_whitespace()
    if match_word("else"):
        pos += 4
        skip_whitespace()
        emit(indent, "else {")
        if pos < n and s[pos] == "{":
            pos += 1
            parse_sequence(indent + 1, "}")
            if pos < n and s[pos] == "}":
                pos += 1
        else:
            parse_statement(indent + 1)
        emit(indent, "}")


def parse_simple_or_header(indent):
    global pos
    start = pos
    i = pos

    while i < n:
        c = s[i]
        if c == '"' or c == "'":
            i = skip_literal(i)
        elif c == ";" or c == "{" or c == "}":
            break
        else:
            i += 1

    if i >= n:
        raw = s[start:n].strip()
        if raw:
            emit(indent, raw)
        pos = n
        return

    if s[i] == ";":
        raw = s[start:i + 1].strip()
        if raw:
            emit(indent, raw)
        pos = i + 1
    elif s[i] == "{":
        raw = s[start:i].strip()
        if raw:
            emit(indent, raw)
        pos = i
        parse_block(indent)
    else:
        raw = s[start:i].strip()
        if raw:
            emit(indent, raw)
        pos = i


def parse_statement(indent):
    global pos
    skip_whitespace()
    if pos >= n:
        return

    if s[pos] == "{":
        parse_block(indent)
        return

    if match_word("for"):
        parse_loop(indent, "for")
    elif match_word("while"):
        parse_loop(indent, "while")
    elif match_word("if"):
        parse_if(indent)
    else:
        parse_simple_or_header(indent)


def parse_sequence(indent, stop):
    while True:
        skip_whitespace()
        if pos >= n:
            return
        if stop and s[pos] == stop:
            return
        parse_statement(indent)


def main():
    global s, n, pos
    data = sys.stdin.buffer.read().decode("utf-8", "replace")
    s = data.split("\n")[0]
    n = len(s)
    pos = 0
    parse_sequence(0, "")
    sys.stdout.write("\n".join(out) + "\n")


main()
