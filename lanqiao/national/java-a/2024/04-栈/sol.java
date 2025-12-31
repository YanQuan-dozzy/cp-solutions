// 蓝桥杯 2024 国赛 Java A 组 · D · 栈
// 洛谷 P12288  https://www.luogu.com.cn/problem/P12288
// 算法：双向链表（数组实现）+ 值→节点映射。新数已存在时先摘掉旧节点再插到表头，
//       同时增量维护「相邻两数奇偶性不同」的对数；复杂度 O(n)
// 提交蓝桥杯时把类名改成 Main
import java.io.BufferedInputStream;
import java.io.IOException;

public class sol {

    public static void main(String[] args) throws Exception {
        FastScanner fs = new FastScanner();
        int n = fs.nextInt();
        int[] prev = new int[n + 1], next = new int[n + 1];
        byte[] par = new byte[n + 1];                 // 节点上数字的奇偶性
        int[] pos = new int[1_000_001];               // 值 → 节点编号，0 表示不在栈中
        int head = 0, cnt = 0;
        long ans = 0;                                 // 相邻奇偶性不同的对数
        StringBuilder sb = new StringBuilder(n * 3);

        for (int i = 0; i < n; i++) {
            int v = fs.nextInt();
            int p = pos[v];
            if (p != 0) {                             // 旧节点先摘掉
                int a = prev[p], b = next[p];
                if (a != 0 && par[a] != par[p]) ans--;
                if (b != 0 && par[p] != par[b]) ans--;
                if (a != 0 && b != 0 && par[a] != par[b]) ans++;
                if (a != 0) next[a] = b;
                if (b != 0) prev[b] = a;
                if (head == p) head = b;
                prev[p] = next[p] = 0;
            } else {
                p = ++cnt;
                pos[v] = p;
                par[p] = (byte) (v & 1);
            }
            if (head != 0) {                          // 插到表头
                if (par[head] != par[p]) ans++;
                prev[head] = p;
            }
            next[p] = head;
            prev[p] = 0;
            head = p;
            sb.append(ans).append('\n');
        }
        System.out.print(sb);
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
            int v = 0;
            while (c > ' ') { v = v * 10 + (c - '0'); c = read(); }
            return v;
        }
    }
}
