#include <iostream>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    while (N--) {
        vector<bool> borrowed(1001, false);
        vector<int> startTime(1001, 0);

        int count = 0;   // 有效借阅次数
        int total = 0;   // 总阅读时间（分钟）

        int id;
        while (cin >> id) {
            char key, colon;
            int hh, mm;
            cin >> key >> hh >> colon >> mm;

            if (id == 0) break;

            int time = hh * 60 + mm;

            if (key == 'S') {
                // 重新记录开始时间，之前的无效记录会被覆盖
                borrowed[id] = true;
                startTime[id] = time;
            } else if (key == 'E') {
                // 只有存在有效借阅记录时才处理
                if (borrowed[id]) {
                    ++count;
                    total += time - startTime[id];
                    borrowed[id] = false;
                }
            }
        }

        int average = 0;
        if (count > 0) {
            // 四舍五入到整数
            average = (total + count / 2) / count;
        }

        cout << count << ' ' << average << '\n';
    }

    return 0;
}
