// 游园安排（1024）
// 把输入串按「大写字母开头 + 后续小写字母」切成若干名字，求字典序严格递增的最长子序列并输出该子序列。
// 做法：O(n log n) 的 LIS，额外记录每个位置的前驱，最后从末尾回溯拼出答案。
// 复杂度：时间 O(n log n)，空间 O(n)
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string line;
    if (!getline(cin, line)) return 0;

    // 切分名字：每个名字以大写字母开头，后面跟任意个小写字母
    vector<string> name;
    for (size_t i = 0; i < line.size();) {
        size_t j = i + 1;
        while (j < line.size() && islower((unsigned char)line[j])) ++j;
        name.push_back(line.substr(i, j - i));
        i = j;
    }

    const int m = (int)name.size();
    vector<int> tail;                 // tail[k]：长度 k+1 的上升子序列末尾所在下标
    vector<int> from(m, -1);          // from[i]：以 i 结尾的最长上升子序列的前一个下标

    for (int i = 0; i < m; ++i) {
        int lo = 0, hi = (int)tail.size();
        while (lo < hi) {             // 找第一个 >= name[i] 的位置
            int mid = (lo + hi) >> 1;
            if (name[tail[mid]] < name[i]) lo = mid + 1;
            else hi = mid;
        }
        if (lo > 0) from[i] = tail[lo - 1];
        if (lo == (int)tail.size()) tail.push_back(i);
        else tail[lo] = i;
    }

    vector<string> ans;
    for (int i = tail.back(); i != -1; i = from[i]) ans.push_back(name[i]);

    string out;
    out.reserve(line.size());
    for (int i = (int)ans.size() - 1; i >= 0; --i) out += ans[i];
    cout << out << '\n';
    return 0;
}
