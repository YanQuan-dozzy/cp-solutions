#include <bits/stdc++.h>
using namespace std;

int main() {
    string line;
    for (int i = 0; i < 11; ++i) {
        getline(cin, line);
        int c = 0;
        for (char ch : line) if (ch == 'm') ++c;
        cout << c;
    }
    cout << '\n';
    return 0;
}
