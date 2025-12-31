// 蓝桥杯 2024 国赛 Java B 组 · B · 宝塔
// 算法：5×5 拉丁方回溯——每行/每列 1..5 不重复，行先按左右可见数过滤候选排列，
//       填完后再校验上下可见数；题目保证唯一解
// 复杂度：N=5 固定，候选行排列有限，回溯规模很小；提交蓝桥杯时把类名改成 Main
import java.util.*;

public class sol {
    static final int N = 5;
    // 四周提示：左、右（从上到下），上、下（从左到右）
    static final int[] L = {2, 2, 3, 2, 1};
    static final int[] R = {3, 3, 1, 2, 4};
    static final int[] T = {2, 2, 1, 3, 3};
    static final int[] B = {1, 4, 2, 2, 3};

    static int[][] g = new int[N][N];
    static boolean[][] colUsed = new boolean[N][N + 1];
    static List<int[]>[] rowPerms = new List[N];
    static int solutions = 0;
    static String answer = "";

    public static void main(String[] args) {
        for (int r = 0; r < N; r++) {
            rowPerms[r] = new ArrayList<>();
            int[] p = new int[N];
            genPerm(r, p, new boolean[N + 1], 0);
        }
        dfs(0);
        if (solutions != 1) System.err.println("WARN solutions=" + solutions);
        System.out.println(answer);
    }

    // 枚举第 r 行的全排列，只保留满足左右可见数提示的排列
    static void genPerm(int r, int[] p, boolean[] used, int idx) {
        if (idx == N) {
            if (visible(p) == L[r] && visible(reverse(p)) == R[r]) {
                rowPerms[r].add(p.clone());
            }
            return;
        }
        for (int v = 1; v <= N; v++) {
            if (!used[v]) {
                used[v] = true;
                p[idx] = v;
                genPerm(r, p, used, idx + 1);
                used[v] = false;
            }
        }
    }

    // 从左到右能看到的宝塔个数（比前面所有都高才算可见）
    static int visible(int[] p) {
        int mx = 0, c = 0;
        for (int x : p) {
            if (x > mx) { mx = x; c++; }
        }
        return c;
    }

    static int[] reverse(int[] p) {
        int[] q = new int[N];
        for (int i = 0; i < N; i++) q[i] = p[N - 1 - i];
        return q;
    }

    static void dfs(int r) {
        if (r == N) {
            // 校验每一列的上下可见数提示
            for (int c = 0; c < N; c++) {
                int[] col = new int[N];
                for (int i = 0; i < N; i++) col[i] = g[i][c];
                if (visible(col) != T[c] || visible(reverse(col)) != B[c]) return;
            }
            solutions++;
            StringBuilder sb = new StringBuilder();
            for (int[] row : g) for (int x : row) sb.append(x);
            answer = sb.toString();
            return;
        }
        for (int[] p : rowPerms[r]) {
            boolean ok = true;
            for (int c = 0; c < N; c++) {
                if (colUsed[c][p[c]]) { ok = false; break; }
            }
            if (!ok) continue;
            for (int c = 0; c < N; c++) {
                g[r][c] = p[c];
                colUsed[c][p[c]] = true;
            }
            dfs(r + 1);
            for (int c = 0; c < N; c++) colUsed[c][p[c]] = false;
        }
    }
}
