// 蓝桥杯 2025 省赛 Java B 组 · F · 数组翻转
// 算法：翻转一次可以把同一个值的两段连续区间拼在一起，答案为 max_v v*(该值最长两段长度之和)；复杂度 O(n)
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
        int[] a = new int[n];
        int maxV = 0;
        for (int i = 0; i < n; i++) {
            a[i] = fs.nextInt();
            if (a[i] > maxV) maxV = a[i];
        }

        int[] best = new int[maxV + 1];
        int[] second = new int[maxV + 1];
        for (int i = 0; i < n; ) {
            int j = i;
            while (j + 1 < n && a[j + 1] == a[i]) j++;
            int len = j - i + 1, v = a[i];
            if (len > best[v]) {
                second[v] = best[v];
                best[v] = len;
            } else if (len > second[v]) {
                second[v] = len;
            }
            i = j + 1;
        }

        long ans = 0;
        for (int v = 1; v <= maxV; v++) {
            long cand = (long) v * (best[v] + second[v]);
            if (cand > ans) ans = cand;
        }
        StringBuilder sb = new StringBuilder();
        sb.append(ans).append('\n');
        System.out.print(sb);
    }
}
