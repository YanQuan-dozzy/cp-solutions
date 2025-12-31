#include <iostream>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int a[3][3];
    int sum = 0;

    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            cin >> a[i][j];
            sum += a[i][j];
        }
    }

    // 1~9 的总和为 45，0 位置实际是缺失的数字
    int missing = 45 - sum;
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            if (a[i][j] == 0) {
                a[i][j] = missing;
            }
        }
    }

    // 刮开三个位置
    for (int i = 0; i < 3; ++i) {
        int x, y;
        cin >> x >> y;
        cout << a[x - 1][y - 1] << '\n';
    }

    int direction;
    cin >> direction;

    int lineSum = 0;

    if (direction >= 1 && direction <= 3) {
        // 横向
        int r = direction - 1;
        for (int c = 0; c < 3; ++c) {
            lineSum += a[r][c];
        }
    } else if (direction >= 4 && direction <= 6) {
        // 纵向
        int c = direction - 4;
        for (int r = 0; r < 3; ++r) {
            lineSum += a[r][c];
        }
    } else if (direction == 7) {
        // 主对角线
        for (int i = 0; i < 3; ++i) {
            lineSum += a[i][i];
        }
    } else {
        // 副对角线
        for (int i = 0; i < 3; ++i) {
            lineSum += a[i][2 - i];
        }
    }

    int prize[25] = {
        0, 0, 0, 0, 0, 0,
        10000,  // 6
        36,     // 7
        720,    // 8
        360,    // 9
        80,     // 10
        252,    // 11
        108,    // 12  <-- 修正处
        72,     // 13
        54,     // 14
        180,    // 15
        72,     // 16
        180,    // 17
        119,    // 18
        36,     // 19
        306,    // 20
        1080,   // 21
        144,    // 22
        1800,   // 23
        3600    // 24
    };

    cout << prize[lineSum] << '\n';

    return 0;
}
