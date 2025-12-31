// 蓝桥杯 2026 省赛 Java C 组 · A · 小青蛙跳荷叶
// 算法：在编号 1..2026 的荷叶上做 BFS（每步 −2/−1/+1/+2），求 2026 → 1021 的最短步数；复杂度 O(2026)
// 提交蓝桥杯时把类名改成 Main
import java.util.ArrayDeque;
import java.util.Arrays;

public class sol {
    public static void main(String[] args) {
        final int N = 2026, START = 2026, TARGET = 1021;
        int[] dist = new int[N + 3];
        Arrays.fill(dist, -1);
        ArrayDeque<Integer> q = new ArrayDeque<>();
        dist[START] = 0;
        q.add(START);
        int[] jump = {1, -1, 2, -2};
        while (!q.isEmpty()) {
            int u = q.poll();
            if (u == TARGET) break;
            for (int d : jump) {
                int v = u + d;
                if (v < 1 || v > N || dist[v] != -1) continue;
                dist[v] = dist[u] + 1;
                q.add(v);
            }
        }
        System.out.println(dist[TARGET]);
    }
}
