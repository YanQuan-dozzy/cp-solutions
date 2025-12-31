#include <bits/stdc++.h>
using namespace std;

int main() {
    string a, b;
    getline(cin, a);
    getline(cin, b);
    bool del[256] = {false};
    for (unsigned char c : b) del[c] = true;
    string res;
    for (unsigned char c : a)
        if (!del[c]) res += (char)c;
    cout << res << '\n';
    return 0;
}
