// 蓝桥杯 2025 省赛 Java B 组 · H · 研发资源分配
// 算法：把天数按 B 的等级从大到小排成 d_1..d_N，设 x_j 为 d_j 的日期编号。最优结构是
//       「前 m-1 天平局、第 m 天必败、后面全胜」，答案 = max(0, max_m (sum(x) - (prefix_m + x_m)))；复杂度 O(n)
// 提交蓝桥杯时把类名改成 Main
import java.io.*;
import java.util.*;

public class sol {
    static class FastScanner {
        private final InputStream in = System.in;
        private final byte[] buf = new byte[1 << 16];
        private int ptr = 0, len = 0;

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
            do {
                c = read();
            } while (c <= ' ' && c != -1);
            while (c > ' ') {
                r = r * 10 + (c - '0');
                c = read();
            }
            return r;
        }
    }

    public static void main(String[] args) throws Exception {
        FastScanner fs = new FastScanner();
        int n = fs.nextInt();
        int[] dayOf = new int[n + 1];          // dayOf[v] = B 提交等级 v 的那一天的日期编号
        for (int i = 1; i <= n; i++) dayOf[fs.nextInt()] = i;

        long total = (long) n * (n + 1) / 2;
        long prefix = 0, best = 0;
        for (int v = n; v >= 1; v--) {
            long x = dayOf[v];                 // 第 m 项（按 B 的等级降序）
            prefix += x;
            long cand = total - (prefix + x);  // 前 m-1 天平，第 m 天败，其余胜
            if (cand > best) best = cand;
        }

        StringBuilder sb = new StringBuilder();
        sb.append(best).append('\n');
        System.out.print(sb);
    }
}
