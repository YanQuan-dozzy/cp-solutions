// 蓝桥杯 2026 省赛 Java B 组 · D · 量子态叠加计数器
// 算法：把「区间内 1 的个数为 K」转成「前缀和之差为 K」，按前缀值计数；复杂度 O(N*T)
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
            int c = read();
            while (c <= ' ' && c != -1) c = read();
            int x = 0;
            while (c > ' ') {
                x = x * 10 + c - '0';
                c = read();
            }
            return x;
        }
    }

    public static void main(String[] args) throws Exception {
        FastScanner fs = new FastScanner();
        int n = fs.nextInt(), t = fs.nextInt(), k = fs.nextInt();
        int[] pre = new int[t + 1];
        int[] cnt = new int[t + 2];
        long ans = 0;
        for (int i = 0; i < n; i++) {
            pre[0] = 0;
            for (int j = 1; j <= t; j++) pre[j] = pre[j - 1] + fs.nextInt();
            Arrays.fill(cnt, 0);
            cnt[0] = 1;                       // 空前缀
            for (int j = 1; j <= t; j++) {
                int need = pre[j] - k;        // 需要的前缀值
                if (need >= 0) ans += cnt[need];
                cnt[pre[j]]++;
            }
        }
        System.out.println(ans);
    }
}
