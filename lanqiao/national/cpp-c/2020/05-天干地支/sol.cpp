// 蓝桥杯 2020 国赛 C/C++ C 组 · E · 天干地支
// 做法：以 2020 年庚子为锚点，天干 10 循环、地支 12 循环，按年份差取模得下标，拼接拼音输出。
// 复杂度：O(1)。
#include <bits/stdc++.h>
using namespace std;

int main() {
    int y;
    cin >> y;
    // 天干：甲乙丙丁戊己庚辛壬癸；地支：子丑寅卯辰巳午未申酉戌亥
    string gan[10] = {"jia", "yi", "bing", "ding", "wu", "ji",
                      "geng", "xin", "ren", "gui"};
    string zhi[12] = {"zi", "chou", "yin", "mao", "chen", "si",
                      "wu", "wei", "shen", "you", "xu", "hai"};
    int d = y - 2020;
    int gi = ((6 + d) % 10 + 10) % 10;   // 2020 天干为庚（下标 6）
    int zi = ((0 + d) % 12 + 12) % 12;   // 2020 地支为子（下标 0）
    cout << gan[gi] << zhi[zi] << "\n";
    return 0;
}
