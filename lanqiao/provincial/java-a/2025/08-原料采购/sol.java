// 蓝桥杯 2025 省赛 Java A 组 · H · 原料采购
// 算法：行驶费只取决于最远点，枚举最远点 f，用按价格的大根堆放掉最贵的、只留最便宜的 m 个单位；复杂度 O(n log n)
// 提交蓝桥杯时把类名改成 Main
import java.io.*;
import java.util.*;

public class sol {
    public static void main(String[] args) throws Exception {
        FastScanner fs = new FastScanner(System.in);
        int n = fs.nextInt();
        long m = fs.nextLong(), o = fs.nextLong();

        PriorityQueue<long[]> pq = new PriorityQueue<>((u, v) -> Long.compare(v[0], u[0]));
        long vol = 0, cost = 0;
        long ans = Long.MAX_VALUE;
        for (int i = 0; i < n; ++i) {
            long a = fs.nextLong(), b = fs.nextLong(), c = fs.nextLong();
            pq.add(new long[]{a, b});
            vol += b;
            cost += a * b;
            while (vol > m) {                       // 只保留最便宜的 m 个单位
                long[] top = pq.poll();
                long take = Math.min(vol - m, top[1]);
                vol -= take;
                cost -= take * top[0];
                if (top[1] > take) pq.add(new long[]{top[0], top[1] - take});
            }
            if (vol == m) {
                long cand = cost + o * c;           // 行驶费按最远点 c 计
                if (cand < ans) ans = cand;
            }
        }
        System.out.println(ans == Long.MAX_VALUE ? -1 : ans);
    }

    static class FastScanner {
        private final InputStream in;
        private final byte[] buf = new byte[1 << 16];
        private int len = 0, ptr = 0;
        FastScanner(InputStream in) { this.in = in; }
        private int read() {
            if (ptr >= len) {
                try { len = in.read(buf); ptr = 0; } catch (Exception e) { len = -1; }
                if (len <= 0) return -1;
            }
            return buf[ptr++];
        }
        int nextInt() {
            int c, sgn = 1, r = 0;
            do { c = read(); } while (c != -1 && (c < '0' || c > '9') && c != '-');
            if (c == '-') { sgn = -1; c = read(); }
            while (c >= '0' && c <= '9') { r = r * 10 + c - '0'; c = read(); }
            return r * sgn;
        }
        long nextLong() {
            int c, sgn = 1;
            long r = 0;
            do { c = read(); } while (c != -1 && (c < '0' || c > '9') && c != '-');
            if (c == '-') { sgn = -1; c = read(); }
            while (c >= '0' && c <= '9') { r = r * 10 + c - '0'; c = read(); }
            return r * sgn;
        }
    }
}
