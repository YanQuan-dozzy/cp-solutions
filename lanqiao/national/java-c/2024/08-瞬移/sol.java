// 蓝桥杯 2024 国赛 Java C 组 · H · 瞬移
// 算法：位置只有 L 种，一次瞬移的位移只取 (a_i + a_j) mod L，先用 O(n²) 求出可能的位移集合，
//       再在 L 个点上 BFS 求最短步数；复杂度 O(n² + L²)
// 洛谷 P12322  https://www.luogu.com.cn/problem/P12322
// 提交蓝桥杯时把类名改成 Main
import java.io.BufferedInputStream;
import java.io.IOException;
import java.util.ArrayDeque;
import java.util.Arrays;

public class sol {

    public static void main(String[] args) throws Exception {
        FastScanner fs = new FastScanner();
        int n = fs.nextInt(), L = fs.nextInt();
        int[] a = new int[n];
        for (int i = 0; i < n; i++) a[i] = (int) (fs.nextLong() % L);

        boolean[] shift = new boolean[L];
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++) shift[(int) (((long) a[i] + a[j]) % L)] = true;

        int[] dist = new int[L + 1];
        Arrays.fill(dist, -1);
        ArrayDeque<Integer> q = new ArrayDeque<>();
        dist[1] = 0;
        q.add(1);
        while (!q.isEmpty()) {
            int p = q.poll();
            if (p == L) break;
            for (int s = 0; s < L; s++) {
                if (!shift[s]) continue;
                int nx = (int) (((long) p + s - 1) % L + 1);
                if (dist[nx] == -1) {
                    dist[nx] = dist[p] + 1;
                    q.add(nx);
                }
            }
        }
        System.out.println(dist[L]);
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

        int nextInt() throws IOException { return (int) nextLong(); }

        long nextLong() throws IOException {
            int c = read();
            while (c <= ' ') c = read();
            long v = 0;
            while (c > ' ') { v = v * 10 + (c - '0'); c = read(); }
            return v;
        }
    }
}
