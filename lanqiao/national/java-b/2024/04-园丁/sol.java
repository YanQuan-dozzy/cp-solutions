// 蓝桥杯 2024 国赛 Java B 组 · D · 园丁
// 算法：两数乘积为完全平方数，当且仅当二者的「平方自由核」（去掉所有平方因子后的乘积）相同。
//       对每个有 ≥2 个儿子的结点，每种核至多保留一个儿子，其余儿子全部修改；
//       各父结点之间相互独立，答案求和。
// 复杂度：分解质因数 O(n·π(√A))，树上统计 O(n)；提交蓝桥杯时把类名改成 Main
import java.io.*;
import java.util.*;

public class sol {
    public static void main(String[] args) throws Exception {
        BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
        int n = Integer.parseInt(br.readLine().trim());
        StringTokenizer st = new StringTokenizer(br.readLine());
        int[] a = new int[n + 1];
        for (int i = 1; i <= n; i++) a[i] = Integer.parseInt(st.nextToken());

        List<Integer>[] g = new List[n + 1];
        for (int i = 1; i <= n; i++) g[i] = new ArrayList<>();
        for (int i = 0; i < n - 1; i++) {
            st = new StringTokenizer(br.readLine());
            int u = Integer.parseInt(st.nextToken());
            int v = Integer.parseInt(st.nextToken());
            g[u].add(v);
            g[v].add(u);
        }

        // 筛出 √1e9 以内的素数，用于分解每个权值
        int LIM = 31623;
        boolean[] comp = new boolean[LIM + 1];
        ArrayList<Integer> primes = new ArrayList<>();
        for (int i = 2; i <= LIM; i++) {
            if (!comp[i]) {
                primes.add(i);
                for (long j = (long) i * i; j <= LIM; j += i) comp[(int) j] = true;
            }
        }

        int[] kernel = new int[n + 1];
        for (int i = 1; i <= n; i++) kernel[i] = squareFree(a[i], primes);

        //  BFS 定根（根为 1），得到父亲数组与遍历顺序，避免深递归爆栈
        int[] parent = new int[n + 1];
        ArrayDeque<Integer> queue = new ArrayDeque<>();
        queue.add(1);
        parent[1] = -1;
        List<Integer> order = new ArrayList<>();
        while (!queue.isEmpty()) {
            int u = queue.poll();
            order.add(u);
            for (int v : g[u]) {
                if (parent[v] == 0) {
                    parent[v] = u;
                    queue.add(v);
                }
            }
        }

        long ans = 0;
        HashMap<Integer, Integer> freq = new HashMap<>();
        for (int u : order) {
            freq.clear();
            int childCnt = 0;
            for (int v : g[u]) {
                if (parent[v] != u) continue;
                childCnt++;
                int k = kernel[v];
                freq.put(k, freq.getOrDefault(k, 0) + 1);
            }
            // 儿子数 ≥2 时，每种平方自由核至多保留一个儿子，其余都要修改
            if (childCnt >= 2) ans += childCnt - freq.size();
        }
        System.out.println(ans);
    }

    // 求 x 的平方自由核：质因子指数为奇数的那些质因子之积
    static int squareFree(int x, List<Integer> primes) {
        int k = 1;
        for (int p : primes) {
            if ((long) p * p > x) break;
            if (x % p == 0) {
                boolean odd = false;
                while (x % p == 0) {
                    x /= p;
                    odd = !odd;
                }
                if (odd) k *= p;
            }
        }
        if (x > 1) k *= x; // 剩余部分是一个指数为 1 的大素因子
        return k;
    }
}
