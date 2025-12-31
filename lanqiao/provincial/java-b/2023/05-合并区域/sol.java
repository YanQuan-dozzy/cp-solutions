// 蓝桥杯 2023 省赛 Java B 组 · E · 合并区域
// 两块 N×N 的 0/1 方格，可把第二块旋转 0/90/180/270 度后贴在第一块的某条边上（对齐、不重叠），
// 求合并后 1 的最大四连通块大小。N<=50，枚举 4 旋转 × 4 边，BFS 求最大连通块。
// 提交蓝桥杯时把类名改成 Main
import java.io.*;

public class sol {
    static int n;
    static int[][] g1, g2;

    static int[][] rotate(int[][] g, int times) {
        int[][] cur = new int[n][n];
        for (int i = 0; i < n; ++i) cur[i] = g[i].clone();
        for (int t = 0; t < times; ++t) {
            int[][] nx = new int[n][n];
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < n; ++j) nx[j][n - 1 - i] = cur[i][j];
            cur = nx;
        }
        return cur;
    }

    // side: 0=第二块贴在第一块右侧, 1=左侧, 2=下方, 3=上方
    static int evaluate(int[][] b, int side) {
        int R = (side >= 2) ? 2 * n : n;
        int C = (side >= 2) ? n : 2 * n;
        int[][] m = new int[R][C];
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j) {
                int r = i, c = j;
                if (side == 0) c = j;
                if (side == 2) r = i;
                m[r][c] = g1[i][j];
            }
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j) {
                int r = i, c = j;
                if (side == 0) { r = i; c = n + j; }
                if (side == 1) { r = i; c = j; }          // 第二块在左
                if (side == 2) { r = n + i; c = j; }
                if (side == 3) { r = i; c = j; }          // 第二块在上
                if (side == 1) m[r][n + c] = b[i][j];
                else if (side == 3) m[n + r][c] = b[i][j];
                else m[r][c] = b[i][j];
            }
        if (side == 1) {   // 左：把第一块整体右移 n
            int[][] mm = new int[n][2 * n];
            for (int i = 0; i < n; ++i) {
                for (int j = 0; j < n; ++j) { mm[i][j] = b[i][j]; mm[i][n + j] = g1[i][j]; }
            }
            m = mm;
        } else if (side == 3) {   // 上：第一块下移
            int[][] mm = new int[2 * n][n];
            for (int i = 0; i < n; ++i) {
                for (int j = 0; j < n; ++j) { mm[i][j] = b[i][j]; mm[n + i][j] = g1[i][j]; }
            }
            m = mm;
        }
        // BFS 最大连通块
        boolean[][] vis = new boolean[m.length][m[0].length];
        int best = 0;
        int[] qr = new int[m.length * m[0].length], qc = new int[m.length * m[0].length];
        for (int i = 0; i < m.length; ++i)
            for (int j = 0; j < m[0].length; ++j) {
                if (m[i][j] == 0 || vis[i][j]) continue;
                int head = 0, tail = 0, cnt = 0;
                qr[tail] = i; qc[tail] = j; ++tail; vis[i][j] = true;
                while (head < tail) {
                    int r = qr[head], c = qc[head]; ++head; ++cnt;
                    int[] dr = {1, -1, 0, 0}, dc = {0, 0, 1, -1};
                    for (int k = 0; k < 4; ++k) {
                        int nr = r + dr[k], nc = c + dc[k];
                        if (nr < 0 || nr >= m.length || nc < 0 || nc >= m[0].length) continue;
                        if (m[nr][nc] == 0 || vis[nr][nc]) continue;
                        vis[nr][nc] = true; qr[tail] = nr; qc[tail] = nc; ++tail;
                    }
                }
                best = Math.max(best, cnt);
            }
        return best;
    }

    public static void main(String[] args) throws Exception {
        StreamTokenizer in = new StreamTokenizer(new BufferedInputStream(System.in));
        in.nextToken(); n = (int) in.nval;
        g1 = new int[n][n]; g2 = new int[n][n];
        for (int i = 0; i < n; ++i) for (int j = 0; j < n; ++j) { in.nextToken(); g1[i][j] = (int) in.nval; }
        for (int i = 0; i < n; ++i) for (int j = 0; j < n; ++j) { in.nextToken(); g2[i][j] = (int) in.nval; }

        int ans = 0;
        for (int rot = 0; rot < 4; ++rot) {
            int[][] b = rotate(g2, rot);
            for (int side = 0; side < 4; ++side) ans = Math.max(ans, evaluate(b, side));
        }
        System.out.println(ans);
    }
}
