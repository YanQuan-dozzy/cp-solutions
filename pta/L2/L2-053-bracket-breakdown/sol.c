#include <stdio.h>
#include <string.h>
#include <ctype.h>

static char s[512];
static int pos = 0;

typedef struct {
    int leaf;
    char val[24];
} Node;

static Node parse(void) {
    Node nd;
    nd.leaf = 0;
    nd.val[0] = '\0';

    if (s[pos] == '(') {
        ++pos;                     /* '(' */
        Node left = parse();
        char op = s[pos++];
        Node right = parse();
        ++pos;                     /* ')' */
        if (left.leaf) fputs(left.val, stdout);
        putchar(op);
        if (right.leaf) fputs(right.val, stdout);
        putchar('\n');
        return nd;
    }

    int st = pos;
    while (s[pos] && isdigit((unsigned char)s[pos])) ++pos;
    int len = pos - st;
    if (len > (int)sizeof(nd.val) - 1) len = (int)sizeof(nd.val) - 1;
    memcpy(nd.val, s + st, (size_t)len);
    nd.val[len] = '\0';
    nd.leaf = 1;
    return nd;
}

int main(void) {
    if (!fgets(s, sizeof(s), stdin)) return 0;
    size_t l = strlen(s);
    while (l && (s[l - 1] == '\n' || s[l - 1] == '\r')) s[--l] = '\0';
    parse();
    return 0;
}
