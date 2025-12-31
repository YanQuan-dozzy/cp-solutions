#include <iostream>
#include <string>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string line;
    const string key = "chi1 huo3 guo1";

    int total = 0;      // 朋友信息总数
    int count = 0;      // 包含关键词的信息条数
    int first = -1;     // 第一次出现的条数

    while (getline(cin, line)) {
        if (line == ".") break;

        ++total;

        if (line.find(key) != string::npos) {
            ++count;
            if (first == -1) first = total;
        }
    }

    cout << total << '\n';

    if (count == 0) {
        cout << "-_-#\n";
    } else {
        cout << first << ' ' << count << '\n';
    }

    return 0;
}
