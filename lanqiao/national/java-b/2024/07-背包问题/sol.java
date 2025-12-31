// 蓝桥杯 2024 国赛 Java B 组 · G · 背包问题
// 算法：物品无限、要求件数 ≥K。先枚举所有恰好 K 件的组合作为初始状态（重量入最小堆），
//       再用类似 Dijkstra 的方式每次取出当前最小重量，向每种物品各加一件扩展；
//       按重量去重，第 L 个被取出的不同重量即为答案。
// 复杂度：初始组合 C(N+K-1,K)，堆扩展约 O((L+S)·N log(L+S))；提交蓝桥杯时把类名改成 Main
import java.io.*;
import java.util.*;

public class sol {
    static int N, K, L;
    static long[] w;
    static HashSet<Long> visited = new HashSet<>();
    static PriorityQueue<Long> heap = new PriorityQueue<>();

    public static void main(String[] args) throws Exception {
        BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
        StringTokenizer st = new StringTokenizer(br.readLine());
        N = Integer.parseInt(st.nextToken());
        K = Integer.parseInt(st.nextToken());
        L = Integer.parseInt(st.nextToken());
        w = new long[N];
        st = new StringTokenizer(br.readLine());
        for (int i = 0; i < N; i++) w[i] = Long.parseLong(st.nextToken());

        // 枚举恰好 K 件的所有组合（可重复选取）作为基础状态
        gen(0, K, 0L);

        int cnt = 0;
        while (!heap.isEmpty()) {
            long cur = heap.poll();
            cnt++;
            if (cnt == L) {
                System.out.println(cur);
                return;
            }
            for (long wi : w) {
                long nxt = cur + wi;
                if (visited.add(nxt)) heap.add(nxt);
            }
        }
    }

    // idx：当前考虑的物品种类；remain：还需选几件；weight：当前重量
    static void gen(int idx, int remain, long weight) {
        if (idx == N) {
            if (remain == 0 && visited.add(weight)) heap.add(weight);
            return;
        }
        for (int c = 0; c <= remain; c++) {
            gen(idx + 1, remain - c, weight + c * w[idx]);
        }
    }
}
