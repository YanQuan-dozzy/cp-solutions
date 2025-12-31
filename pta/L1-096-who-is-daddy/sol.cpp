#include <bits/stdc++.h>
using namespace std;

static int digitSum(const string &s) {
    int r = 0;
    for (char c : s) r += c - '0';
    return r;
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    while (n--) {
        string a, b;
        cin >> a >> b;
        int sa = digitSum(a), sb = digitSum(b);
        long long va = stoll(a), vb = stoll(b);
        bool aOk = sb != 0 && va % sb == 0;
        bool bOk = sa != 0 && vb % sa == 0;
        if (aOk == bOk) puts(va > vb ? "A" : "B");
        else puts(aOk ? "A" : "B");
    }
    return 0;
}
