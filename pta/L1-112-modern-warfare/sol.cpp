#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Cell {
    int value;
    int row;
    int col;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, k;
    cin >> n >> m >> k;

    vector<vector<int>> a(n, vector<int>(m));
    vector<Cell> cells;
    cells.reserve((size_t)n * m);

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            cin >> a[i][j];
            cells.push_back({a[i][j], i, j});
        }
    }

    // 按建筑价值降序排序
    sort(cells.begin(), cells.end(), [](const Cell &x, const Cell &y) {
        return x.value > y.value;
    });

    vector<bool> rowRemoved(n, false);
    vector<bool> colRemoved(m, false);

    int pos = 0;

    for (int step = 0; step < k; ++step) {
        // 找到当前仍然存在的最高价值建筑
        while (pos < (int)cells.size() &&
               (rowRemoved[cells[pos].row] || colRemoved[cells[pos].col])) {
            ++pos;
        }

        // 炸掉它所在的行和列
        rowRemoved[cells[pos].row] = true;
        colRemoved[cells[pos].col] = true;
        ++pos;
    }

    // 输出剩余地图
    for (int i = 0; i < n; ++i) {
        if (rowRemoved[i]) continue;

        bool first = true;
        for (int j = 0; j < m; ++j) {
            if (colRemoved[j]) continue;

            if (!first) cout << ' ';
            cout << a[i][j];
            first = false;
        }
        cout << '\n';
    }

    return 0;
}
