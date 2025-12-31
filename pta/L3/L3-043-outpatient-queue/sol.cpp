#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    vector<int> arr(n), book(n), age(n);
    vector<string> id(n);
    vector<int> owner(n + 1, -1);   // owner[s] = 预约了 s 号的患者下标
    for (int i = 0; i < n; ++i) {
        char buf[16];
        scanf("%d %d %15s %d", &arr[i], &book[i], buf, &age[i]);
        id[i] = buf;
        owner[book[i]] = i;
    }

    vector<char> served(n, 0);
    set<pair<int, int>> elder, normal;   // (预约号, 下标)，按预约号升序
    int p = 0, done = 0, t = 1;

    while (done < n) {
        while (p < n && arr[p] <= t) {           // 到达时间 <= t 的全部入队
            if (age[p] >= 80) elder.insert({book[p], p});
            else normal.insert({book[p], p});
            ++p;
        }

        int who = -1;
        if (t >= 1 && t <= n) {                  // ① 预约了当前号的患者
            int o = owner[t];
            if (o != -1 && !served[o] && arr[o] <= t) who = o;
        }
        if (who == -1 && !elder.empty()) who = elder.begin()->second;    // ② 老人
        if (who == -1 && !normal.empty()) who = normal.begin()->second;  // ③ 普通

        if (who == -1) {                          // 没人等：跳到下一位患者到达
            if (p < n) { t = arr[p]; continue; }
            break;
        }

        if (age[who] >= 80) elder.erase({book[who], who});
        else normal.erase({book[who], who});
        served[who] = 1;
        printf("%d %s\n", t, id[who].c_str());
        ++done;
        ++t;
    }
    return 0;
}
