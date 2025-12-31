#include <bits/stdc++.h>
using namespace std;

int L, N;
vector<vector<int>> compositions;
vector<int> col;
long long answer = 0;

void generateCompositions(int idx, int remain, vector<int>& cur) {
    if (idx == N - 1) {
        cur.push_back(remain);
        compositions.push_back(cur);
        cur.pop_back();
        return;
    }

    for (int x = 0; x <= remain; ++x) {
        cur.push_back(x);
        generateCompositions(idx + 1, remain - x, cur);
        cur.pop_back();
    }
}

void dfs(int row) {
    if (row == N - 1) {
        ++answer;
        return;
    }

    for (const auto& rowValues : compositions) {
        bool valid = true;
        for (int j = 0; j < N; ++j) {
            if (col[j] + rowValues[j] > L) {
                valid = false;
                break;
            }
        }
        if (!valid) continue;

        for (int j = 0; j < N; ++j) col[j] += rowValues[j];
        dfs(row + 1);
        for (int j = 0; j < N; ++j) col[j] -= rowValues[j];
    }
}

int main() {
    cin >> L >> N;

    col.assign(N, 0);
    vector<int> cur;
    generateCompositions(0, L, cur);
    dfs(0);

    cout << answer << '\n';
    return 0;
}
