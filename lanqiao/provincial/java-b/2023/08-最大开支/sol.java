// 蓝桥杯 2023 省赛 Java B 组 · H · 最大开支
// 每人选一个项目或不去；第 i 个项目人均票价 max(K_i*x + B_i, 0)（K_i < 0）。
// 求「无论大家怎么选」的最大总花费，即最大化 Σ max(K_i*x_i+B_i,0)*x_i（Σx_i ≤ N）。
// 贪心：每次把人加到「边际增益最大」的项目上，增益不为正就停（用大根堆）。
// 提交蓝桥杯时把类名改成 Main
import java.io.*;
import java.util.*;

public class sol {
    static long f(long k, long b, long x) {
        long price = k * x + b;
        if (price < 0) price = 0;
        return price * x;
    }

    public static void main(String[] args) throws Exception {
        StreamTokenizer in = new StreamTokenizer(new BufferedInputStream(System.in));
        in.nextToken(); int n = (int) in.nval;
        in.nextToken(); int m = (int) in.nval;
        long[] K = new long[m], B = new long[m];
        for (int i = 0; i < m; ++i) { in.nextToken(); K[i] = (long) in.nval; in.nextToken(); B[i] = (long) in.nval; }

        // 大根堆：(边际增益, 项目号, 当前人数)
        PriorityQueue<long[]> pq = new PriorityQueue<>((p, q) -> Long.compare(q[0], p[0]));
        long[] cur = new long[m];
        for (int i = 0; i < m; ++i) {
            long gain = f(K[i], B[i], 1) - f(K[i], B[i], 0);
            pq.add(new long[]{gain, i, 0});
        }
        long ans = 0;
        for (int step = 0; step < n; ++step) {
            long[] top = pq.poll();
            if (top == null || top[0] <= 0) break;
            ans += top[0];
            int id = (int) top[1];
            long x = top[2] + 1;
            cur[id] = x;
            long gain = f(K[id], B[id], x + 1) - f(K[id], B[id], x);
            pq.add(new long[]{gain, id, x});
        }
        System.out.println(ans);
    }
}
