// 蓝桥杯 2024 省赛 Java B 组 · D · 食堂
// 算法：把「空位能放几个两人寝」抽象成偶数槽位，枚举 4 人寝/3 人寝的摆放数量后两人寝填满剩余槽位；复杂度 O(q·n^3)
// 提交蓝桥杯时把类名改成 Main
import java.io.*;
import java.util.*;

public class sol {
    // 一张空四人桌贡献 2 个「2 人槽」，空六人桌贡献 3 个
    // 放入一个 4 人寝或 3 人寝各消耗 2 个槽（六人桌放第二个 3 人寝只再消耗 1 个）
    static int solve(int a2, int a3, int a4, int b4, int b6) {
        int base = 2 * b4 + 3 * b6;      // 全部桌子都空着时的槽位数
        int limTab = b4 + b6;            // 桌子总数
        int best = 0;
        for (int n4 = 0; n4 <= Math.min(a4, limTab); n4++) {          // 被安排的四人寝数
            for (int n3s = 0; n3s <= Math.min(a3, limTab - n4); n3s++) { // 单独占一张桌的三人寝数
                for (int e = 0; e <= Math.min(a3 / 2, b6); e++) {     // 六人桌上 3+3 的对数
                    if (n3s + 2 * e > a3) break;
                    if (n4 + n3s + e > limTab) break;
                    int slots = base - 2 * n4 - 2 * n3s - 3 * e;
                    if (slots < 0) break;
                    int v = 4 * n4 + 3 * (n3s + 2 * e) + 2 * Math.min(a2, slots);
                    if (v > best) best = v;
                }
            }
        }
        return best;
    }

    public static void main(String[] args) throws Exception {
        BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
        int q = Integer.parseInt(br.readLine().trim());
        StringBuilder sb = new StringBuilder();
        for (int i = 0; i < q; i++) {
            StringTokenizer st = new StringTokenizer(br.readLine());
            int a2 = Integer.parseInt(st.nextToken());
            int a3 = Integer.parseInt(st.nextToken());
            int a4 = Integer.parseInt(st.nextToken());
            int b4 = Integer.parseInt(st.nextToken());
            int b6 = Integer.parseInt(st.nextToken());
            sb.append(solve(a2, a3, a4, b4, b6)).append('\n');
        }
        System.out.print(sb);
    }
}
