// 蓝桥杯 2023 国赛 Java A 组 · I · 单词分类
// 组别：Java A 组
// 洛谷 P12238  https://www.luogu.com.cn/problem/P12238
// 提交蓝桥杯时把类名改成 Main
//
// 思路：一个前缀对应 Trie 上一个结点，它覆盖的单词就是该结点的子树单词集合。
//      "每个单词恰好属于一类" ⟺ 选出的 K 个前缀结点两两没有祖先-后代关系（否则单词会重叠），
//      并且所有单词都被覆盖，也就是在 Trie 上取一个 K 点"割"。
//      树形背包：g[v] = 「只用 v 子树内的结点、且 v 子树内单词全覆盖」时，类数 → 方案数 的多项式
//        · v 是某单词的终点：这个单词只可能由 v（或更短的祖先）覆盖，本层只能选 v → g[v] = x
//        · 否则：g[v] = x（选 v，一个类吃掉整棵子树）+ ∏_{儿子 c} g[c]（不选 v，各儿子各自解决）
//      根不选（前缀必须非空），答案 = ∏_{根的儿子} g[c] 的 x^K 系数。
// 复杂度：O(结点数 × K^2)，结点数 ≤ 10N+1，K ≤ 100。
import java.io.*;

public class sol {
    static final int MOD = 1000000007;
    static final int MAXNODE = 200 * 10 + 5;

    int[][] ch = new int[MAXNODE][3];   // 0=l 1=q 2=b
    boolean[] end = new boolean[MAXNODE];
    int cnt = 1;                        // 根为 0
    int K;

    public static void main(String[] args) throws Exception {
        BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
        String[] head = br.readLine().trim().split("\\s+");
        int n = Integer.parseInt(head[0]);
        sol s = new sol();
        s.K = Integer.parseInt(head[1]);
        java.util.Arrays.fill(s.ch[0], -1);
        for (int i = 0; i < n; i++) s.insert(br.readLine().trim());

        if (s.K <= 0) {                 // 没有空类别，K = 0 无解
            System.out.println(0);
            return;
        }
        // 根不选：各儿子分别解决
        long[] res = new long[s.K + 1];
        res[0] = 1;
        for (int c = 0; c < 3; c++) {
            if (s.ch[0][c] != -1) res = s.mul(res, s.dfs(s.ch[0][c]));
        }
        System.out.println(res[s.K] % MOD);
    }

    void insert(String w) {
        int p = 0;
        for (int i = 0; i < w.length(); i++) {
            char c0 = w.charAt(i);
            int c = c0 == 'l' ? 0 : (c0 == 'q' ? 1 : 2);
            if (ch[p][c] == -1) {
                java.util.Arrays.fill(ch[cnt], -1);
                ch[p][c] = cnt++;
            }
            p = ch[p][c];
        }
        end[p] = true;
    }

    /** g[v]：多项式，g[v][k] = 用 v 子树内的结点覆盖 v 子树内所有单词、恰好 k 类的方案数 */
    long[] dfs(int v) {
        long[] g = new long[K + 1];
        if (end[v]) {                    // 单词终点：只能选 v 自己（1 类）
            g[1] = 1;
            return g;
        }
        g[0] = 1;
        for (int c = 0; c < 3; c++) {
            if (ch[v][c] != -1) g = mul(g, dfs(ch[v][c]));   // 不选 v
        }
        g[1] = (g[1] + 1) % MOD;         // 选 v（吃掉整棵子树，1 类）
        return g;
    }

    /** 多项式乘法，只保留 0..K 项 */
    long[] mul(long[] a, long[] b) {
        long[] r = new long[K + 1];
        for (int i = 0; i <= K; i++) {
            if (a[i] == 0) continue;
            for (int j = 0; i + j <= K; j++) {
                if (b[j] == 0) continue;
                r[i + j] = (r[i + j] + a[i] * b[j]) % MOD;
            }
        }
        return r;
    }
}
