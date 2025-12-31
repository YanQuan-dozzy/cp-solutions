// 蓝桥杯 2025 省赛 C/C++ C 组 · E · 冷热数据队列
//
// 题意：热队列 q1（长 n1）、冷队列 q2（长 n2）。访问 p：
//       不在队列 → 插入 q2 首部；在队列 → 移到 q1 首部；队列满则淘汰尾部；
//       q1 满而 q2 未满时，q1 淘汰的页移入 q2 首部。输出最后两个队列。
// 做法：两个 std::list 模拟，配合 where[值] 与指向结点的迭代器（值域 <= 1e4），
//       删除/移动都是 O(1)；淘汰时按规则处理。
// 复杂度：O(m)
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n1, n2, m;
    if (scanf("%d %d", &n1, &n2) != 2) return 0;
    scanf("%d", &m);
    const int MAXV = 10000;
    vector<int> where(MAXV + 1, 0);                      // 0 不在，1 在 q1，2 在 q2
    vector<list<int>::iterator> it1(MAXV + 1), it2(MAXV + 1);
    list<int> q1, q2;

    for (int i = 0; i < m; ++i) {
        int p;
        scanf("%d", &p);
        if (where[p] == 0) {
            q2.push_front(p);
            it2[p] = q2.begin();
            where[p] = 2;
            while ((int)q2.size() > n2) {                // 冷队列满则淘汰尾部
                int v = q2.back();
                q2.pop_back();
                where[v] = 0;
            }
        } else {
            if (where[p] == 1) q1.erase(it1[p]);
            else q2.erase(it2[p]);
            q1.push_front(p);
            it1[p] = q1.begin();
            where[p] = 1;
            while ((int)q1.size() > n1) {                // 热队列满：尾部淘汰
                int v = q1.back();
                q1.pop_back();
                if ((int)q2.size() < n2) {
                    q2.push_front(v);
                    it2[v] = q2.begin();
                    where[v] = 2;
                } else {
                    where[v] = 0;
                }
            }
        }
    }

    bool first = true;
    for (int v : q1) { printf(first ? "%d" : " %d", v); first = false; }
    puts("");
    first = true;
    for (int v : q2) { printf(first ? "%d" : " %d", v); first = false; }
    puts("");
    return 0;
}
