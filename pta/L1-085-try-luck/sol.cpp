#include <iostream>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int init[6];
    for (int i = 0; i < 6; ++i) {
        cin >> init[i];
    }

    int n;
    cin >> n;

    for (int i = 0; i < 6; ++i) {
        bool used[7] = {false};
        used[init[i]] = true;  // 初始点数也算已经出现过

        int result = 0;

        // 每次选择当前还没出现过的最大点数
        for (int k = 0; k < n; ++k) {
            for (int point = 6; point >= 1; --point) {
                if (!used[point]) {
                    used[point] = true;
                    result = point;
                    break;
                }
            }
        }

        if (i > 0) cout << ' ';
        cout << result;
    }

    cout << '\n';
    return 0;
}
