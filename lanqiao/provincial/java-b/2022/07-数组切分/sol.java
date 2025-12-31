// 蓝桥杯 2022 省赛 Java B 组 · G · 数组切分
// 算法：dp[i] 表示前 i 个数的切分方案数，枚举最后一段起点时增量维护最值，区间 [j+1,i] 合法当且仅当 max-min == i-j-1；复杂度 O(n^2)
// 提交蓝桥杯时把类名改成 Main
import java.io.InputStream;
import java.io.IOException;

public class sol {
    static final int MOD = 1_000_000_007;

    public static void main(String[] args) throws Exception {
        FastScanner fs = new FastScanner(System.in);
        int n = fs.nextInt();
        int[] a = new int[n + 1];
        for (int i = 1; i <= n; i++) a[i] = fs.nextInt();

        int[] dp = new int[n + 1];
        dp[0] = 1;
        for (int i = 1; i <= n; i++) {
            int mn = a[i], mx = a[i];
            long sum = 0;
            for (int j = i - 1; j >= 0; j--) {          // 最后一段是 a[j+1..i]
                if (j < i - 1) {                        // 向左扩展一格，把 a[j+1] 并入
                    if (a[j + 1] < mn) mn = a[j + 1];
                    if (a[j + 1] > mx) mx = a[j + 1];
                }
                // 长度为 i-j 的排列能组成连续自然数 <=> 极差 = 长度-1（且元素互不相同，A 本身是排列）
                if (mx - mn == i - j - 1) {
                    sum += dp[j];
                    if (sum >= MOD) sum -= MOD;
                }
            }
            dp[i] = (int) sum;
        }
        System.out.println(dp[n]);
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
