#include <iostream>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> teams(n);
    int maxTeams = 0;

    for (int i = 0; i < n; ++i) {
        cin >> teams[i];
        maxTeams = max(maxTeams, teams[i]);
    }

    vector<vector<int>> ans(n);
    int seat = 0;
    int lastSchool = -1;

    // team：第几支队伍；player：队内第几位；school：学校
    for (int team = 0; team < maxTeams; ++team) {
        for (int player = 0; player < 10; ++player) {
            for (int school = 0; school < n; ++school) {
                if (teams[school] <= team) continue;

                // 上一名也是同校学生，需要隔位
                if (lastSchool == school) {
                    seat += 2;
                } else {
                    ++seat;
                }

                ans[school].push_back(seat);
                lastSchool = school;
            }
        }
    }

    for (int i = 0; i < n; ++i) {
        cout << "#" << i + 1 << '\n';

        for (int j = 0; j < (int)ans[i].size(); ++j) {
            if (j % 10 != 0) cout << ' ';
            cout << ans[i][j];
            if (j % 10 == 9) cout << '\n';
        }
    }

    return 0;
}
