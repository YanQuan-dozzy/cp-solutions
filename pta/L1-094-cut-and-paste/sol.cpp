#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    if (!(cin >> s)) return 0;
    int n;
    cin >> n;
    while (n--) {
        int a, b;
        string c, d;
        cin >> a >> b >> c >> d;
        string clip = s.substr(a - 1, b - a + 1);
        s = s.substr(0, a - 1) + s.substr(b);
        string pat = c + d;
        size_t pos = s.find(pat);
        if (pos == string::npos) s += clip;
        else s = s.substr(0, pos) + c + clip + d + s.substr(pos + pat.size());
    }
    cout << s << "\n";
    return 0;
}
