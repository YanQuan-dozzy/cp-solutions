// 蓝桥杯 2025 省赛 Java B 组 · D · 魔法科考试
// 算法：埃氏筛出 <= n+m 的素数，对每个素数 p 检查是否存在 a_i + b_j = p；复杂度 O((n+m) log log(n+m) + sum_{p prime <= n+m} p)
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
        int n = fs.nextInt(), m = fs.nextInt();
        int limit = n + m;
        int cap = Math.max(limit, 20000);        // a_i, b_i 上限 20000，可能超过 n+m
        boolean[] hasA = new boolean[cap + 1];
        boolean[] hasB = new boolean[cap + 1];
        int maxA = 0, maxB = 0;
        for (int i = 0; i < n; i++) {
            int v = fs.nextInt();
            hasA[v] = true;
            if (v > maxA) maxA = v;
        }
        for (int i = 0; i < m; i++) {
            int v = fs.nextInt();
            hasB[v] = true;
            if (v > maxB) maxB = v;
        }

        boolean[] comp = new boolean[limit + 1];
        for (int i = 2; (long) i * i <= limit; i++)
            if (!comp[i])
                for (int j = i * i; j <= limit; j += i) comp[j] = true;

        int ans = 0;
        for (int p = 2; p <= limit; p++) {
            if (comp[p]) continue;
            int lo = Math.max(1, p - maxB);
            int hi = Math.min(maxA, p - 1);
            for (int x = lo; x <= hi; x++) {
                if (hasA[x] && hasB[p - x]) {
                    ans++;
                    break;
                }
            }
        }
        StringBuilder sb = new StringBuilder();
        sb.append(ans).append('\n');
        System.out.print(sb);
    }
}
