#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    if (!(cin >> s)) return 0;
    bool seen[10] = {false};
    for (char c : s) seen[c - '0'] = true;
    vector<int> arr;
    for (int d = 9; d >= 0; --d)
        if (seen[d]) arr.push_back(d);
    int pos[10];
    for (int i = 0; i < (int)arr.size(); ++i) pos[arr[i]] = i;

    cout << "int[] arr = new int[]{";
    for (int i = 0; i < (int)arr.size(); ++i) cout << (i ? "," : "") << arr[i];
    cout << "};\n";

    cout << "int[] index = new int[]{";
    for (int i = 0; i < (int)s.size(); ++i) cout << (i ? "," : "") << pos[s[i] - '0'];
    cout << "};\n";
    return 0;
}
