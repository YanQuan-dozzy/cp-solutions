#include <bits/stdc++.h>
using namespace std;

string go(const string &a) {
    string s;
    for (size_t i = 1; i < a.size(); ++i)
        if ((a[i] - '0') % 2 == (a[i - 1] - '0') % 2)
            s += max(a[i], a[i - 1]);
    return s;
}

int main() {
    string a, b;
    getline(cin, a);
    getline(cin, b);
    string x = go(a), y = go(b);
    cout << x << "\n";
    if (x != y) cout << y << "\n";
    return 0;
}
