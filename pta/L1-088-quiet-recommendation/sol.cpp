#include <iostream>
#include <algorithm>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k, s;
    cin >> n >> k >> s;

    int normalCnt[291] = {0};  // 天梯赛分数范围 0~290
    int answer = 0;

    for (int i = 0; i < n; ++i) {
        int tianti, pat;
        cin >> tianti >> pat;

        if (tianti < 175) continue;

        if (pat >= s) {
            // PAT 达标，可以直接额外推荐
            ++answer;
        } else {
            // 普通学生，按天梯赛分数分组
            ++normalCnt[tianti];
        }
    }

    // 每个分数段每批次最多推荐一个普通学生
    for (int score = 175; score <= 290; ++score) {
        answer += min(normalCnt[score], k);
    }

    cout << answer << '\n';
    return 0;
}
