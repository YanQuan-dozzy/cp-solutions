#include <bits/stdc++.h>
using namespace std;

static string signature(const string& s) {
    string sig;
    size_t i = 0, n = s.size();
    while (i < n) {
        while (i < n && s[i] == ' ') ++i;
        if (i >= n) break;
        sig.push_back(s[i]);
        while (i < n && s[i] != ' ') ++i;
    }
    return sig;
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    string line;
    getline(cin, line); // 吃掉换行
    unordered_map<string, vector<string>> mp;
    for (int i = 0; i < n; ++i) {
        getline(cin, line);
        mp[signature(line)].push_back(line);
    }
    for (auto& kv : mp) sort(kv.second.begin(), kv.second.end());

    int m;
    scanf("%d", &m);
    getline(cin, line);
    while (m--) {
        getline(cin, line);
        auto it = mp.find(signature(line));
        if (it == mp.end()) {
            printf("%s\n", line.c_str());
        } else {
            for (size_t k = 0; k < it->second.size(); ++k) {
                if (k) printf("|");
                printf("%s", it->second[k].c_str());
            }
            printf("\n");
        }
    }
    return 0;
}
