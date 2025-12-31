// 蓝桥杯 2025 省赛 Java B 组 · G · 2 的幂
// 算法：只关心每个数贡献的 2 的因子个数，先做一次「每个元素买到至少 t 个因子」的代价预处理，
//       再对因子总数做 0/1 背包（dp[j] = 凑到至少 j 个因子的最小总代价）；复杂度 O(n*k*17)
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

    static final int LIM = 100000;
    static final long INF = Long.MAX_VALUE / 4;

    public static void main(String[] args) throws Exception {
        FastScanner fs = new FastScanner();
        int n = fs.nextInt(), k = fs.nextInt();
        long[] dp = new long[k + 1];
        Arrays.fill(dp, INF);
        dp[0] = 0;

        for (int idx = 0; idx < n; idx++) {
            int a = fs.nextInt();
            // 选项：t = 能达到的因子个数下界，cost = 最小加数
            int[] optT = new int[18];
            int[] optC = new int[18];
            int cnt = 0;
            optT[cnt] = 0;
            optC[cnt++] = 0;
            for (int t = 1; t <= 16; t++) {
                int p = 1 << t;
                int c = (p - a % p) % p;          // a 补到 2^t 的倍数
                if (a + c <= LIM) {
                    optT[cnt] = t;
                    optC[cnt++] = c;
                }
            }

            long[] nd = new long[k + 1];
            Arrays.fill(nd, INF);
            for (int s = 0; s <= k; s++) {
                if (dp[s] >= INF) continue;
                for (int o = 0; o < cnt; o++) {
                    int ns = s + optT[o];
                    if (ns > k) ns = k;
                    long val = dp[s] + optC[o];
                    if (val < nd[ns]) nd[ns] = val;
                }
            }
            dp = nd;
        }

        StringBuilder sb = new StringBuilder();
        sb.append(dp[k] >= INF ? -1 : dp[k]).append('\n');
        System.out.print(sb);
    }
}
