// 蓝桥杯 2024 省赛 Java B 组 · F · 星际旅行
// 算法：从每个点 BFS 求到所有点的最短距离并做距离前缀计数，每个询问 O(1)；复杂度 O(n(n+m)+Q)
// 提交蓝桥杯时把类名改成 Main
import java.io.*;

public class sol {
    static int[] head, to, nxt;
    static int edgeCnt;

    static void addEdge(int u, int v) {
        to[edgeCnt] = v; nxt[edgeCnt] = head[u]; head[u] = edgeCnt++;
    }

    public static void main(String[] args) throws Exception {
        StreamTokenizer in = new StreamTokenizer(new BufferedInputStream(System.in));
        in.nextToken(); int n = (int) in.nval;
        in.nextToken(); int m = (int) in.nval;
        in.nextToken(); int Q = (int) in.nval;

        head = new int[n + 1];
        to = new int[2 * m];
        nxt = new int[2 * m];
        java.util.Arrays.fill(head, -1);
        for (int i = 0; i < m; i++) {
            in.nextToken(); int a = (int) in.nval;
            in.nextToken(); int b = (int) in.nval;
            addEdge(a, b);
            addEdge(b, a);
        }

        // pref[v][d]：与 v 距离 <= d 的星球数
        int[][] pref = new int[n + 1][n + 2];
        int[] dist = new int[n + 1];
        int[] queue = new int[n + 1];
        for (int s = 1; s <= n; s++) {
            java.util.Arrays.fill(dist, -1);
            int qh = 0, qt = 0;
            dist[s] = 0;
            queue[qt++] = s;
            while (qh < qt) {
                int u = queue[qh++];
                for (int e = head[u]; e != -1; e = nxt[e]) {
                    int v = to[e];
                    if (dist[v] == -1) {
                        dist[v] = dist[u] + 1;
                        queue[qt++] = v;
                    }
                }
            }
            int[] cnt = new int[n + 2];
            for (int v = 1; v <= n; v++) if (dist[v] >= 0) cnt[dist[v]]++;  // 只统计能到达的星球
            int run = 0;
            for (int d = 0; d <= n; d++) {
                run += cnt[d];
                pref[s][d] = run;
            }
            pref[s][n + 1] = run;
        }

        long sum = 0;
        for (int i = 0; i < Q; i++) {
            in.nextToken(); int x = (int) in.nval;
            in.nextToken(); int y = (int) in.nval;
            sum += pref[x][Math.min(y, n + 1)];
        }
        StringBuilder sb = new StringBuilder();
        sb.append(String.format("%.2f", (double) sum / Q));
        System.out.print(sb);
    }
}
