// 蓝桥杯 2026 省赛 Java B 组 · F · 擂台赛
// 算法：把「i 是否出战成功」建成函数图上的树形 DP（失败者的目标必须成功、每个环不能全成功），
//       环部分枚举首点状态后线性推进；复杂度 O(n)
// 提交蓝桥杯时把类名改成 Main
import java.io.*;

public class sol {
    static final int INF = 1 << 29;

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
        int n = fs.nextInt();
        int[] a = new int[n + 1];
        int[] indeg = new int[n + 1];
        for (int i = 1; i <= n; i++) {
            a[i] = fs.nextInt();
            indeg[a[i]]++;
        }

        // 每个点的孩子累加器（孩子指「目标擂台是 v」的选手）
        int[] sumOut = new int[n + 1];   // 孩子全部失败时的代价和
        int[] sumIn = new int[n + 1];    // 孩子全部成功时的代价和
        int[] base = new int[n + 1];     // 每个孩子取 min(成功, 失败)
        int[] delta = new int[n + 1];    // 孩子成功相对失败的额外代价最小值
        int[] nch = new int[n + 1];      // 孩子个数
        boolean[] hasIn = new boolean[n + 1];
        java.util.Arrays.fill(delta, INF);

        int[] queue = new int[n + 1];
        int head = 0, tail = 0;
        for (int v = 1; v <= n; v++) if (indeg[v] == 0) queue[tail++] = v;

        while (head < tail) {
            int v = queue[head++];
            int ci, co;                        // ci: v 成功的最优代价；co: v 失败的最优代价
            if (nch[v] == 0) {
                ci = 0;
                co = 0;
            } else {
                ci = sumOut[v];                // 孩子全部失败 => 没有擂台被 v 使用
                int alt = hasIn[v] ? 0 : delta[v];
                if (alt < INF && 1 + base[v] + alt < ci) ci = 1 + base[v] + alt;
                co = 1 + sumIn[v];             // v 失败 => 所有孩子必须成功，且 v 一定被使用
            }
            int p = a[v];
            sumOut[p] += co;
            sumIn[p] += ci;
            base[p] += Math.min(ci, co);
            if (ci <= co) hasIn[p] = true;
            else if (ci - co < delta[p]) delta[p] = ci - co;
            nch[p]++;
            if (--indeg[p] == 0) queue[tail++] = p;
        }

        long total = 0;
        boolean[] vis = new boolean[n + 1];
        int[] cyc = queue;                     // 复用已出队的数组存环上点
        for (int s = 1; s <= n; s++) {
            if (indeg[s] == 0 || vis[s]) continue;
            int k = 0, x = s;
            while (!vis[x]) {
                vis[x] = true;
                cyc[k++] = x;
                x = a[x];
            }
            // cyc[0] -> cyc[1] -> ... -> cyc[k-1] -> cyc[0]
            int v0 = cyc[0];
            int A0 = treeIn0(v0, sumOut, base, hasIn, delta, nch);   // v0 成功、前驱失败
            int B0 = 1 + base[v0];                                    // v0 成功、前驱成功
            int D0 = 1 + sumIn[v0];                                   // v0 失败、前驱成功
            long best = INF;
            for (int s1 = 0; s1 < 2; s1++) {                          // s1 = 1 表示 cyc[0] 成功
                long f00 = INF, f01 = INF, f10 = INF, f11 = INF;       // f[前驱是否成功][是否已出现失败]
                if (s1 == 1) f10 = 0;
                else f01 = 0;
                for (int j = 1; j < k; j++) {
                    int v = cyc[j];
                    int A = treeIn0(v, sumOut, base, hasIn, delta, nch);
                    int B = 1 + base[v];
                    int D = 1 + sumIn[v];
                    long n00 = INF, n01 = INF, n10 = INF, n11 = INF;
                    if (f00 < INF) n10 = Math.min(n10, f00 + A);       // 前驱失败 -> 本点只能成功
                    if (f01 < INF) n11 = Math.min(n11, f01 + A);
                    if (f10 < INF) {
                        n01 = Math.min(n01, f10 + D);                  // 本点失败
                        n10 = Math.min(n10, f10 + B);                  // 本点成功
                    }
                    if (f11 < INF) {
                        n01 = Math.min(n01, f11 + D);
                        n11 = Math.min(n11, f11 + B);
                    }
                    f00 = n00; f01 = n01; f10 = n10; f11 = n11;
                }
                if (s1 == 1) {
                    // 收尾：cyc[k-1] 若也成功则整个环都成功（非法），故只能取 f01 / f11
                    best = Math.min(best, f01 + A0);
                    best = Math.min(best, f11 + B0);
                } else {
                    // cyc[0] 失败 => 前驱必须成功
                    best = Math.min(best, f01 + D0);
                    best = Math.min(best, f11 + D0);
                }
            }
            total += best;
        }
        System.out.println(total);
    }

    /** v 成功、其前驱失败时的子树最优代价（只看挂在 v 上的树孩子） */
    static int treeIn0(int v, int[] sumOut, int[] base, boolean[] hasIn, int[] delta, int[] nch) {
        if (nch[v] == 0) return 0;
        int res = sumOut[v];
        int alt = hasIn[v] ? 0 : delta[v];
        if (alt < INF && 1 + base[v] + alt < res) res = 1 + base[v] + alt;
        return res;
    }
}
