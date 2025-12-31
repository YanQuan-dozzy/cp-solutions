// 蓝桥杯 2025 国赛 Java B 组 · F · 道具摆放
// 算法：排成目标排列所需最少相邻交换次数 = 排列逆序对个数 inv（树状数组统计）。
//       多做一对「换过去再换回来」的往返交换只增加 2 次，故可完成次数为 inv+2t，
//       必须是 M 的倍数且与 inv 同奇偶。M 为偶数时倍数全偶，inv 为奇数则无解；
//       M 为奇数时倍数奇偶交替，取 ≥inv 的最小合法倍数。
// 复杂度 O(N log N)；提交蓝桥杯时把类名改成 Main
import java.io.BufferedReader;
import java.io.IOException;
import java.io.InputStreamReader;
import java.util.StringTokenizer;

public class sol {
    public static void main(String[] args) throws IOException {
        BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
        StringTokenizer st = new StringTokenizer(br.readLine());
        int n = Integer.parseInt(st.nextToken());
        long m = Long.parseLong(st.nextToken());
        st = new StringTokenizer(br.readLine());
        int[] p = new int[n];
        for (int i = 0; i < n; i++) p[i] = Integer.parseInt(st.nextToken());

        // 树状数组统计逆序对
        Fenwick bit = new Fenwick(n);
        long inv = 0;
        for (int i = 0; i < n; i++) {
            int x = p[i];
            inv += i - bit.query(x);   // 前面已经出现且比 x 大的个数
            bit.add(x, 1);
        }

        long ans;
        if (inv == 0) {
            ans = 0;
        } else if (m % 2 == 0) {
            if (inv % 2 == 1) {
                ans = -1;              // 倍数全为偶，无法凑出奇数逆序对
            } else {
                ans = (inv + m - 1) / m * m;
            }
        } else {
            long cand = (inv + m - 1) / m * m;
            if (((cand - inv) & 1) != 0) cand += m;  // 奇偶不符再加一个周期（M 奇数，奇偶翻转）
            ans = cand;
        }
        System.out.println(ans);
    }

    static class Fenwick {
        final int[] tree;
        Fenwick(int n) { tree = new int[n + 1]; }
        void add(int i, int v) {
            for (; i < tree.length; i += i & -i) tree[i] += v;
        }
        int query(int i) {
            int s = 0;
            for (; i > 0; i -= i & -i) s += tree[i];
            return s;
        }
    }
}
