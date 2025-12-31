// 蓝桥杯 2023 省赛 Java B 组 · I · 魔法阵
// 魔法可免去路径上连续 K 条边的伤害（K <= 10）。答案 = min over (u,v)（v 可由 u 恰好 K 步走到）
// dist0[u] + distN[v]：魔法窗口之前走到 u、之后的 K 条边免费、剩下的从 v 到终点。
// dist0/distN 用 Dijkstra；「恰好 K 步可达」用 K 轮位集（long[] 位图）传播。
// 提交蓝桥杯时把类名改成 Main
import java.io.*;
import java.util.*;

public class sol {
    static int n, K, M;
    static int[] eu, ev, ew;
    static ArrayList<int[]>[] adj;

    static long[] dijkstra(int src) {
        long[] dist = new long[n];
        Arrays.fill(dist, Long.MAX_VALUE / 4);
        PriorityQueue<long[]> pq = new PriorityQueue<>((a, b) -> Long.compare(a[0], b[0]));
        dist[src] = 0;
        pq.add(new long[]{0, src});
        while (!pq.isEmpty()) {
            long[] cur = pq.poll();
            if (cur[0] > dist[(int) cur[1]]) continue;
            int u = (int) cur[1];
            for (int[] e : adj[u]) {
                int v = e[0], w = e[1];
                if (dist[u] + w < dist[v]) {
                    dist[v] = dist[u] + w;
                    pq.add(new long[]{dist[v], v});
                }
            }
        }
        return dist;
    }

    public static void main(String[] args) throws Exception {
        StreamTokenizer in = new StreamTokenizer(new BufferedInputStream(System.in));
        in.nextToken(); n = (int) in.nval;
        in.nextToken(); K = (int) in.nval;
        in.nextToken(); M = (int) in.nval;
        eu = new int[M]; ev = new int[M]; ew = new int[M];
        adj = new ArrayList[n];
        for (int i = 0; i < n; ++i) adj[i] = new ArrayList<>();
        for (int i = 0; i < M; ++i) {
            in.nextToken(); int u = (int) in.nval;
            in.nextToken(); int v = (int) in.nval;
            in.nextToken(); int w = (int) in.nval;
            eu[i] = u; ev[i] = v; ew[i] = w;
            adj[u].add(new int[]{v, w});
            adj[v].add(new int[]{u, w});
        }
        long[] d0 = dijkstra(0), dN = dijkstra(n - 1);

        int W = (n + 63) >> 6;
        long[][] cur = new long[n][W];
        for (int u = 0; u < n; ++u) cur[u][u >> 6] |= 1L << (u & 63);
        for (int step = 0; step < K; ++step) {
            long[][] nxt = new long[n][W];
            for (int e = 0; e < M; ++e) {
                int u = eu[e], v = ev[e];
                for (int k = 0; k < W; ++k) {
                    nxt[u][k] |= cur[v][k];
                    nxt[v][k] |= cur[u][k];
                }
            }
            cur = nxt;
        }
        final long INF = Long.MAX_VALUE / 4;
        long ans = INF;
        for (int u = 0; u < n; ++u) {
            if (d0[u] >= INF) continue;
            for (int k = 0; k < W; ++k) {
                long bits = cur[u][k];
                while (bits != 0) {
                    int b = Long.numberOfTrailingZeros(bits);
                    bits &= bits - 1;
                    int v = (k << 6) + b;
                    if (v >= n) continue;
                    if (dN[v] >= INF) continue;
                    ans = Math.min(ans, d0[u] + dN[v]);
                }
            }
        }
        System.out.println(ans >= INF ? -1 : ans);
    }
}
