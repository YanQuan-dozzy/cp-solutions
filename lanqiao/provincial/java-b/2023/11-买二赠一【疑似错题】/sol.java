// 蓝桥杯 2023 省赛 Java B 组 · K · 买二赠一【疑似错题】
// 与 F 题同题。注意：常见贪心（每次免费拿「不超过较便宜者一半」的最贵物品）在本目录的
// 官方样例 2（12 23 25 25 50 50 -> 150）上不成立，最优解是「先买 50、50 免费 23，
// 再买 25、25 免费 12」。这里改用「枚举配对数 k：前 2k 个当购买对，其余从大到小匹配优惠券」，
// 规模小（n <= 2000）时精确，规模更大时退化为贪心。详见 README。
// 提交蓝桥杯时把类名改成 Main
import java.io.*;
import java.util.*;

public class sol {
    public static void main(String[] args) throws Exception {
        StreamTokenizer in = new StreamTokenizer(new BufferedInputStream(System.in));
        in.nextToken();
        int n = (int) in.nval;
        int[] a = new int[n];
        for (int i = 0; i < n; ++i) { in.nextToken(); a[i] = (int) in.nval; }
        Arrays.sort(a);
        long total = 0;
        for (int v : a) total += v;
        if (n > 2000) {                 // 大规模退化为经典贪心
            TreeMap<Integer, Integer> mp = new TreeMap<>();
            for (int v : a) mp.merge(v, 1, Integer::sum);
            long ans = 0;
            int bought = 0;
            while (!mp.isEmpty()) {
                int price = mp.lastKey();
                remove(mp, price);
                ans += price;
                if (++bought == 2) {
                    bought = 0;
                    Integer free = mp.floorKey(price / 2);
                    if (free != null) remove(mp, free);
                }
            }
            System.out.println(ans);
            return;
        }
        // 小规模：枚举配对数 k，前 2k 个（最贵的）作为购买对
        long best = total;
        int[] desc = new int[n];
        for (int i = 0; i < n; ++i) desc[i] = a[n - 1 - i];
        for (int k = 1; 2 * k <= n; ++k) {
            // 优惠券（降序）：desc[1]/2, desc[3]/2, ... ；候选（降序）：desc[2k..]
            long freed = 0;
            int ci = 2 * k;                 // 候选指针
            for (int p = 1; p < 2 * k; p += 2) {   // 第 (p+1)/2 张券
                long cap = desc[p] / 2;
                while (ci < n && desc[ci] > cap) ++ci;   // 这个候选太大，任何券都放不下
                if (ci >= n) break;
                freed += desc[ci];
                ++ci;
            }
            best = Math.min(best, total - freed);
        }
        System.out.println(best);
    }

    static void remove(TreeMap<Integer, Integer> mp, int key) {
        Integer cur = mp.get(key);
        if (cur == null) return;
        if (cur == 1) mp.remove(key); else mp.put(key, cur - 1);
    }
}
