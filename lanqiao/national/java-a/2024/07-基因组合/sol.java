// 蓝桥杯 2024 国赛 Java A 组 · G · 基因组合（题号 20125，Java 版）
// 题意：两人先后各取一个基因做异或，先手激进（最大化）、后手稳健（最小化）。
//   求 max_i min_{j≠i}(a_i ^ a_j) 与 min_i max_{j≠i}(a_i ^ a_j)。
// 做法：01 字典树（带子树计数）维护「其余」基因：
//   对每个 i，先把 a[i] 计数 −1 摘掉，再查它与其余元素的最大/最小异或，最后加回去。
//   必须真的摘掉，否则会拿 a[i]^a[i]=0 这类非法配对（重复值、单值元素时必错）。
// 复杂度 O(n * 30)；提交蓝桥杯时把类名改成 Main
import java.io.BufferedInputStream;
import java.io.IOException;

public class sol {
    static int[][] son;
    static int[] cnt;
    static int tot = 0;

    static void add(int x, int delta) {
        int e = 0;
        cnt[e] += delta;
        for (int i = 29; i >= 0; i--) {
            int k = (x >> i) & 1;
            if (son[k][e] == 0) son[k][e] = ++tot;
            e = son[k][e];
            cnt[e] += delta;
        }
    }

    static int queryMax(int x) {
        int e = 0, ans = 0;
        for (int i = 29; i >= 0; i--) {
            int k = (x >> i) & 1;
            int w = 1 - k;
            if (son[w][e] != 0 && cnt[son[w][e]] > 0) {
                e = son[w][e];
                ans |= (1 << i);
            } else {
                e = son[k][e];
            }
        }
        return ans;
    }

    static int queryMin(int x) {
        int e = 0, ans = 0;
        for (int i = 29; i >= 0; i--) {
            int k = (x >> i) & 1;
            if (son[k][e] != 0 && cnt[son[k][e]] > 0) {
                e = son[k][e];
            } else {
                e = son[1 - k][e];
                ans |= (1 << i);
            }
        }
        return ans;
    }

    public static void main(String[] args) throws Exception {
        FastScanner fs = new FastScanner();
        int n = fs.nextInt();
        int[] a = new int[n];
        int cap = n * 31 + 5;
        son = new int[2][cap];
        cnt = new int[cap];
        for (int i = 0; i < n; i++) {
            a[i] = fs.nextInt();
            add(a[i], 1);
        }

        int maxOfMin = 0;                  // 小蓝先手：max_i min_{j≠i}
        int minOfMax = Integer.MAX_VALUE;  // 小桥先手：min_i max_{j≠i}
        for (int i = 0; i < n; i++) {
            add(a[i], -1);
            int mi = queryMin(a[i]);
            int mx = queryMax(a[i]);
            if (mi > maxOfMin) maxOfMin = mi;
            if (mx < minOfMax) minOfMax = mx;
            add(a[i], 1);
        }
        System.out.println(maxOfMin + " " + minOfMax);
    }

    static class FastScanner {
        private final BufferedInputStream in = new BufferedInputStream(System.in);
        private final byte[] buf = new byte[1 << 16];
        private int len = 0, ptr = 0;

        private int read() throws IOException {
            if (ptr >= len) {
                len = in.read(buf);
                ptr = 0;
                if (len <= 0) return -1;
            }
            return buf[ptr++];
        }

        int nextInt() throws IOException {
            int c = read();
            while (c <= ' ') c = read();
            int sign = 1;
            if (c == '-') { sign = -1; c = read(); }
            int v = 0;
            while (c > ' ') { v = v * 10 + (c - '0'); c = read(); }
            return v * sign;
        }
    }
}
