// 蓝桥杯 2024 国赛 Java B 组 · H · 最优路径
// 算法：按连通分量处理。BFS 求根到各点的异或距离 d[v]；非树边（含自环、重边）的环异或
//       d[u]⊕d[v]⊕w 插入异或线性基。任意 x→y 路径的风险值为 d[x]⊕d[y] 再异或若干环异或，
//       用线性基把该值压到最小；枚举分量内所有不同点对取最小值。
// 复杂度 O(N^2·B + M·B)，B=31；提交蓝桥杯时把类名改成 Main
import java.io.*;
import java.util.*;

public class sol {
    static int N, M;
    static List<int[]>[] g;
    static long[] d;
    static boolean[] vis;

    public static void main(String[] args) throws Exception {
        BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
        StringTokenizer st = new StringTokenizer(br.readLine());
        N = Integer.parseInt(st.nextToken());
        M = Integer.parseInt(st.nextToken());
        g = new List[N + 1];
        for (int i = 1; i <= N; i++) g[i] = new ArrayList<>();
        for (int i = 0; i < M; i++) {
            st = new StringTokenizer(br.readLine());
            int u = Integer.parseInt(st.nextToken());
            int v = Integer.parseInt(st.nextToken());
            int w = Integer.parseInt(st.nextToken());
            g[u].add(new int[]{v, w});
            g[v].add(new int[]{u, w});
        }

        d = new long[N + 1];
        vis = new boolean[N + 1];
        long ans = Long.MAX_VALUE;

        for (int s = 1; s <= N; s++) {
            if (vis[s]) continue;
            ArrayList<Integer> comp = new ArrayList<>();
            long[] basis = new long[31];
            ArrayDeque<Integer> q = new ArrayDeque<>();
            q.add(s);
            vis[s] = true;
            d[s] = 0;

            while (!q.isEmpty()) {
                int u = q.poll();
                comp.add(u);
                for (int[] e : g[u]) {
                    int v = e[0], w = e[1];
                    if (!vis[v]) {
                        vis[v] = true;
                        d[v] = d[u] ^ w;
                        q.add(v);
                    } else {
                        // 回边 / 重边 / 自环：对应环的异或和
                        insert(basis, d[u] ^ d[v] ^ w);
                    }
                }
            }

            // 起点终点必须是两个不同的点，单点分量不参与枚举
            if (comp.size() >= 2) {
                for (int i = 0; i < comp.size(); i++) {
                    for (int j = i + 1; j < comp.size(); j++) {
                        long x = d[comp.get(i)] ^ d[comp.get(j)];
                        ans = Math.min(ans, minimize(basis, x));
                    }
                }
            }
        }

        System.out.println(ans == Long.MAX_VALUE ? -1 : ans);
    }

    // 向线性基插入一个数
    static void insert(long[] b, long x) {
        for (int i = 30; i >= 0; i--) {
            if (((x >> i) & 1) == 0) continue;
            if (b[i] == 0) { b[i] = x; return; }
            x ^= b[i];
        }
    }

    // 用线性基把 x 异或上任意基向量后压到最小
    static long minimize(long[] b, long x) {
        for (int i = 30; i >= 0; i--) {
            if (b[i] != 0 && (x ^ b[i]) < x) x ^= b[i];
        }
        return x;
    }
}
