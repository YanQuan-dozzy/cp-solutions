// 蓝桥杯 2025 国赛 Java B 组 · I · 隔离网络
// 算法：正向每轮在每个连通块删掉编号最小的边；反向看待——从空图按编号从大到小加边，
//       并查集维护连通块，d 记录该块在正向删除中经历的轮数。
//       连接两个不同块：合并后 d=max(dA,dB)+1；块内成环：d+1。全局最大值即操作轮数。
// 复杂度 O(M α(N))；提交蓝桥杯时把类名改成 Main
import java.io.BufferedReader;
import java.io.IOException;
import java.io.InputStreamReader;
import java.util.StringTokenizer;

public class sol {
    public static void main(String[] args) throws IOException {
        BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
        StringTokenizer st = new StringTokenizer(br.readLine());
        int N = Integer.parseInt(st.nextToken());
        int M = Integer.parseInt(st.nextToken());
        int[] eu = new int[M + 1];
        int[] ev = new int[M + 1];
        for (int i = 1; i <= M; i++) {
            st = new StringTokenizer(br.readLine());
            eu[i] = Integer.parseInt(st.nextToken());
            ev[i] = Integer.parseInt(st.nextToken());
        }

        int[] parent = new int[N + 1];
        int[] d = new int[N + 1];
        for (int i = 1; i <= N; i++) parent[i] = i;

        int ans = 0;
        for (int i = M; i >= 1; i--) {
            int ru = find(parent, eu[i]);
            int rv = find(parent, ev[i]);
            if (ru != rv) {
                parent[ru] = rv;
                d[rv] = Math.max(d[ru], d[rv]) + 1;
                ans = Math.max(ans, d[rv]);
            } else {
                d[ru]++;
                ans = Math.max(ans, d[ru]);
            }
        }
        System.out.println(ans);
    }

    static int find(int[] parent, int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        return x;
    }
}
