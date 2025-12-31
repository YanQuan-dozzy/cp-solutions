#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    // 优化标准输入输出
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    if (!(cin >> n)) return 0;

    // N1~N9 分别代表 9 种前后缀组合，W代表单独的 'w'
    long long N1 = 0, N2 = 0, N3 = 0, N4 = 0, N5 = 0, N6 = 0, N7 = 0, N8 = 0, N9 = 0, W = 0;
    long long base_score = 0; // 内部原本就有的 owo

    for (int i = 0; i < n; ++i) {
        string s;
        cin >> s;

        if (s == "w") {
            W++;
        } else {
            int len = s.length();
            int internal = 0;
            for (int j = 0; j + 2 < len; ++j) {
                if (s[j] == 'o' && s[j+1] == 'w' && s[j+2] == 'o') {
                    internal++;
                }
            }
            base_score += internal;

            // 提取前后缀特征
            bool L_wo = (len >= 2 && s[0] == 'w' && s[1] == 'o');
            bool L_o = (len >= 1 && s[0] == 'o');
            
            bool R_ow = (len >= 2 && s[len-2] == 'o' && s[len-1] == 'w');
            bool R_o = (len >= 1 && s[len-1] == 'o');

            int L_type = 0;
            if (L_wo) L_type = 2; else if (L_o) L_type = 1;

            int R_type = 0;
            if (R_ow) R_type = 1; else if (R_o) R_type = 2;

            // 严格分配到 9 种类型
            if (R_type == 1 && L_type == 2) N1++;      // OW, WO
            else if (R_type == 1 && L_type == 1) N2++; // OW, O
            else if (R_type == 1 && L_type == 0) N3++; // OW, None
            else if (R_type == 2 && L_type == 2) N4++; // O, WO
            else if (R_type == 2 && L_type == 1) N5++; // O, O
            else if (R_type == 2 && L_type == 0) N6++; // O, None
            else if (R_type == 0 && L_type == 2) N7++; // None, WO
            else if (R_type == 0 && L_type == 1) N8++; // None, O
            else N9++;                                 // None, None
        }

        // ================= 核心计算逻辑 =================
        long long current_base = base_score;
        
        // 类型 2 (ow) 和 类型 4 (wo) 可以无限自我相连，只留下 1 个对外接口
        long long temp_n2 = (N2 > 0) ? 1 : 0;
        if (N2 > 0) current_base += N2 - 1;
        
        long long temp_n4 = (N4 > 0) ? 1 : 0;
        if (N4 > 0) current_base += N4 - 1;

        // 供需匹配（二分图最优匹配思想）
        long long S1 = N1 + temp_n2 + N3; // 接口1 (OW) 供应
        long long D1 = temp_n2 + N5 + N8; // 接口1 (O)  需求
        long long m1 = min(S1, D1);

        long long S2 = temp_n4 + N5 + N6; // 接口2 (O)  供应
        long long D2 = N1 + temp_n4 + N7; // 接口2 (WO) 需求
        long long m2 = min(S2, D2);

        // 使用多余的 O 供应和 O 需求来配合 W 获取 +1 得分
        long long rem_D1 = max(0LL, D1 - m1);
        long long rem_S2 = max(0LL, S2 - m2);
        long long w_used = min({rem_D1, rem_S2, W}); // 注意这里的大括号用于匹配多项 min

        // 无闭环惩罚下的理论最高增加值
        long long ans = current_base + m1 + m2 + w_used;

        // ================= 破环惩罚与置换逻辑 =================
        long long penalty = 0;
        
        // 判断两座桥梁 (IF1 和 IF2) 是否被中心节点串联
        bool connected = (N5 > 0) || (N1 + w_used > 0);

        if (connected) {
            // 如果连接成一个整体，检查是否处于"绝对完美且没有外部破局点"的自闭环
            bool perfectly_matched = (N1 + w_used == N5);
            bool no_open = (N3 == 0 && N6 == 0 && N7 == 0 && N8 == 0);
            if (perfectly_matched && no_open && N5 > 0) {
                penalty = 1;
            }
        } else {
            // 彼此不相连时，分别检查 IF1 岛和 IF2 岛是否陷入自闭环
            bool n2_cycle = (temp_n2 > 0 && N3 == 0 && N8 == 0);
            bool n4_cycle = (temp_n4 > 0 && N6 == 0 && N7 == 0);
            
            if (n2_cycle && n4_cycle && W > w_used) {
                // 【绝杀置换】如果两边都成了自闭环，但我们手头刚好有盈余的 W 
                // 我们可以花费 1 个 W 强行把两边连起来：代价是双岛合并，Penalty 从 2 降为 1！
                penalty = 1; 
            } else {
                if (n2_cycle) penalty++;
                if (n4_cycle) penalty++;
            }
        }

        ans -= penalty;
        cout << ans << "\n";
    }

    return 0;
}
