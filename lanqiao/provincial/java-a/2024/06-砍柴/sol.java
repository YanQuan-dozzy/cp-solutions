// 蓝桥杯 2024 省赛 Java A 组 · F · 砍柴
// 与 2024 省赛研究生组 J 题同题：x 必败 ⇔ 对所有素数 p<=x，x-p 都必胜。
// 反向标记：x 未被标记为必胜即必败，随之把所有 x+p 标记为必胜。
// 提交蓝桥杯时把类名改成 Main
public class sol {
    public static void main(String[] args) throws Exception {
        final int LIM = 100000;
        boolean[] comp = new boolean[LIM + 1];
        int[] primes = new int[10000];
        int pc = 0;
        for (int i = 2; i <= LIM; ++i) {
            if (!comp[i]) {
                primes[pc++] = i;
                for (long j = 1L * i * i; j <= LIM; j += i) comp[(int) j] = true;
            }
        }
        boolean[] win = new boolean[LIM + 1];
        for (int x = 0; x <= LIM; ++x) {
            if (win[x]) continue;
            for (int k = 0; k < pc; ++k) {
                int p = primes[k];
                if (x + p > LIM) break;
                win[x + p] = true;
            }
        }
        FastScanner fs = new FastScanner(System.in);
        int T = fs.nextInt();
        StringBuilder sb = new StringBuilder();
        while (T-- > 0) {
            int x = fs.nextInt();
            sb.append(win[x] ? '1' : '0').append('\n');
        }
        System.out.print(sb);
    }

    static class FastScanner {
        private final java.io.InputStream in;
        private final byte[] buf = new byte[1 << 16];
        private int len = 0, ptr = 0;
        FastScanner(java.io.InputStream in) { this.in = in; }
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
    }
}
