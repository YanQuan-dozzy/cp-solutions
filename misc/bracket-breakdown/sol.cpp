#include <bits/stdc++.h>
using namespace std;

struct Node { bool leaf; string val; };
string s;
int pos = 0;

Node parseExpr() {
    if (s[pos] == '(') {
        ++pos; // '('
        Node left = parseExpr();
        char op = s[pos++];
        Node right = parseExpr();
        ++pos; // ')'
        if (left.leaf) printf("%s", left.val.c_str());
        printf("%c", op);
        if (right.leaf) printf("%s", right.val.c_str());
        printf("\n");
        return {false, ""};
    } else {
        int st = pos;
        while (pos < (int)s.size() && isdigit((unsigned char)s[pos])) ++pos;
        return {true, s.substr(st, pos - st)};
    }
}

int main() {
    getline(cin, s);
    if (!s.empty() && s.back() == '\r') s.pop_back();
    parseExpr();
    return 0;
}
