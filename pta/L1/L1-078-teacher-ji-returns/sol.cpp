#include <iostream>
#include <string>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    cin.ignore();  // 消耗第一行末尾的换行符

    for (int i = 0; i < n; ++i) {
        string problem;
        getline(cin, problem);

        // 签到题，吉老师会跳过
        if (problem.find("qiandao") != string::npos ||
            problem.find("easy") != string::npos) {
            continue;
        }

        // 已经做完了 M 道可做的题，当前这道就是正在做的题
        if (m == 0) {
            cout << problem << '\n';
            return 0;
        }

        --m;  // 做完一道非签到题
    }

    // 所有打算做的题都已做完
    cout << "Wo AK le\n";
    return 0;
}
