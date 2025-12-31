#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M, Smax;
    cin >> N >> M >> Smax;

    vector<string> tracks(N);
    for (int i = 0; i < N; ++i) cin >> tracks[i];

    vector<int> ptr(N, 0);
    stack<char> basket;
    string answer;

    int button;
    while (cin >> button && button != -1) {
        if (button == 0) {
            if (!basket.empty()) {
                answer += basket.top();
                basket.pop();
            }
        } else {
            int id = button - 1;
            if (ptr[id] >= M) continue;

            if ((int)basket.size() == Smax) {
                answer += basket.top();
                basket.pop();
            }

            basket.push(tracks[id][ptr[id]++]);
        }
    }

    cout << answer << '\n';
    return 0;
}
