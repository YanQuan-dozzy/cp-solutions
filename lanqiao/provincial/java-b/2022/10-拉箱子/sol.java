// 蓝桥杯 2022 省赛 Java B 组 · J · 拉箱子
// 算法：对每个终点 T 做一次"逆向"BFS（状态 = 箱子位置 + 小人位置），统计能到达"箱子已在 T"的状态数；复杂度 O(自由格^3)
// 提交蓝桥杯时把类名改成 Main
import java.io.InputStream;
import java.io.IOException;
import java.util.ArrayDeque;

public class sol {
    public static void main(String[] args) throws Exception {
        FastScanner fs = new FastScanner(System.in);
        int n = fs.nextInt(), m = fs.nextInt();
        boolean[][] free = new boolean[n][m];
        int total = n * m;
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++)
                free[i][j] = fs.nextInt() == 0;

        int[] dr = {-1, 1, 0, 0}, dc = {0, 0, -1, 1};
        boolean[] vis = new boolean[total * total];
        long ans = 0;

        for (int tr = 0; tr < n; tr++) {
            for (int tc = 0; tc < m; tc++) {
                if (!free[tr][tc]) continue;
                int T = tr * m + tc;
                java.util.Arrays.fill(vis, false);
                ArrayDeque<Integer> q = new ArrayDeque<>();
                // 逆向 BFS 的起点：箱子已经在终点，小人站在其它任意空地
                for (int pr = 0; pr < n; pr++) {
                    for (int pc = 0; pc < m; pc++) {
                        if (!free[pr][pc]) continue;
                        int p = pr * m + pc;
                        if (p == T) continue;
                        int s = T * total + p;
                        if (!vis[s]) { vis[s] = true; q.add(s); }
                    }
                }
                while (!q.isEmpty()) {
                    int s = q.poll();
                    int b = s / total, p = s % total;
                    int br = b / m, bc = b % m, pr = p / m, pc = p % m;
                    // 逆「走路」：小人原来可以在 p 的任一相邻空地 q（q 不能是箱子）
                    for (int k = 0; k < 4; k++) {
                        int qr = pr + dr[k], qc = pc + dc[k];
                        if (qr < 0 || qr >= n || qc < 0 || qc >= m) continue;
                        if (!free[qr][qc]) continue;
                        int nq = qr * m + qc;
                        if (nq == b) continue;
                        int ns = b * total + nq;
                        if (!vis[ns]) { vis[ns] = true; q.add(ns); }
                    }
                    // 逆「拉箱子」：正过程是小人站在与箱子相邻的 b（p0=b）上、朝 b->p 方向走一步，
                    // 把原来在 2b-p 的箱子拉到 b，于是前驱状态是 (箱子 2b-p，小人 b)
                    int manhattan = Math.abs(br - pr) + Math.abs(bc - pc);
                    int b0r = 2 * br - pr, b0c = 2 * bc - pc;
                    if (manhattan == 1 && b0r >= 0 && b0r < n && b0c >= 0 && b0c < m && free[b0r][b0c]) {
                        int b0 = b0r * m + b0c;
                        int ns = b0 * total + b;
                        if (!vis[ns]) { vis[ns] = true; q.add(ns); }
                    }
                }
                // 统计合法初始局面：小人、箱子、终点两两不同
                for (int b = 0; b < total; b++) {
                    if (b == T) continue;
                    for (int p = 0; p < total; p++) {
                        if (p == T || p == b) continue;
                        if (vis[b * total + p]) ans++;
                    }
                }
            }
        }
        System.out.println(ans);
    }

    static class FastScanner {
        private final InputStream in;
        private final byte[] buf = new byte[1 << 16];
        private int ptr = 0, len = 0;

        FastScanner(InputStream is) { in = is; }

        private int read() throws IOException {
            if (ptr >= len) {
                len = in.read(buf);
                ptr = 0;
                if (len <= 0) return -1;
            }
            return buf[ptr++];
        }

        int nextInt() throws IOException {
            int c, r = 0;
            do { c = read(); } while (c != -1 && (c < '0' || c > '9'));
            while (c >= '0' && c <= '9') { r = r * 10 + (c - '0'); c = read(); }
            return r;
        }
    }
}
