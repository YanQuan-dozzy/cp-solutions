// 蓝桥杯 2023 国赛 Java B 组 · G · 电动车
// 洛谷 P12222  https://www.luogu.com.cn/problem/P12222
// 思路：要求任意两城之间都存在一条路径，使路径上最大单边电量尽量小——这是最小瓶颈路问题。
// 全图所有点对的最小瓶颈路最大值，等于最小生成树（MST）中的最大边权；
// 用 Kruskal 按边权从小到大加边，记录加入 MST 的最大边即可；不连通输出 -1。
// 复杂度 O(M log M)。
// 提交蓝桥杯时把类名改成 Main
import java.io.*;
import java.util.*;

public class sol {
    static int[] parent;

    public static void main(String[] args) throws Exception {
        BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
        StringTokenizer st = new StringTokenizer(br.readLine());
        int n = Integer.parseInt(st.nextToken());
        int m = Integer.parseInt(st.nextToken());

        int[][] edges = new int[m][3];
        for (int i = 0; i < m; i++) {
            st = new StringTokenizer(br.readLine());
            edges[i][0] = Integer.parseInt(st.nextToken());
            edges[i][1] = Integer.parseInt(st.nextToken());
            edges[i][2] = Integer.parseInt(st.nextToken());
        }

        Arrays.sort(edges, (a, b) -> Integer.compare(a[2], b[2]));

        parent = new int[n + 1];
        for (int i = 1; i <= n; i++) parent[i] = i;

        int ans = 0, cnt = 0;
        for (int[] e : edges) {
            if (union(e[0], e[1])) {
                cnt++;
                ans = Math.max(ans, e[2]);
            }
        }

        if (n == 1) { System.out.println(0); return; }
        System.out.println(cnt == n - 1 ? ans : -1);
    }

    static int find(int x) {
        while (parent[x] != x) { parent[x] = parent[parent[x]]; x = parent[x]; }
        return x;
    }

    static boolean union(int a, int b) {
        int fa = find(a), fb = find(b);
        if (fa == fb) return false;
        parent[fa] = fb;
        return true;
    }
}
