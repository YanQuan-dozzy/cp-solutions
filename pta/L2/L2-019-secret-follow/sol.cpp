#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    unordered_set<string> followed;
    for (int i = 0; i < N; ++i) {
        string id;
        cin >> id;
        followed.insert(id);
    }

    int M;
    cin >> M;

    vector<pair<string, int>> likes(M);
    long long total = 0;

    for (int i = 0; i < M; ++i) {
        cin >> likes[i].first >> likes[i].second;
        total += likes[i].second;
    }

    vector<string> answer;
    for (const auto& [id, cnt] : likes) {
        if (1LL * cnt * M > total && !followed.count(id)) answer.push_back(id);
    }

    if (answer.empty()) {
        cout << "Bing Mei You\n";
    } else {
        sort(answer.begin(), answer.end());
        for (const string& id : answer) cout << id << '\n';
    }

    return 0;
}
