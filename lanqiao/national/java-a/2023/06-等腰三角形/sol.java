// 蓝桥杯 2023 国赛 Java A 组 · F · 等腰三角形
// 组别：Python A 组 · Java A 组
// 洛谷 P10989  https://www.luogu.com.cn/problem/P10989
// 提交蓝桥杯时把类名改成 Main
//
// 思路：任取三个都要是等腰三角形 ⟹ 最终序列里最多只有两种不同的数（出现三种不同的数，
//      取这三个数就凑不成等腰）。设较小的数为 x（出现 p 次）、较大的为 y，则
//        p ≤ 1 时自动满足；(x,x,y) 要能成三角形还需要 2x > y。
//      排序后"小的那几个改成 x、大的那几个改成 y"是最优的（交换论证），于是枚举分界点 p：
//        · 前缀取中位数 x、后缀取中位数 y，若 y 超出 [x+1, 2x-1] 就夹紧；
//        · 只把 x 抬到刚好满足 2x > y（y 保持后缀中位数）；
//        · 约束取等 y = 2x-1，此时代价 F(x) 是凸函数，二分出最优 x；
//      再与"全部改成同一个数（中位数）"取最小。
// 复杂度：O(n log n + n log A)；对拍 6006 组与暴力一致。
import java.io.*;
import java.util.*;

public class sol {
    static int n;
    static long[] a;
    static long[] pre;      // 前缀和

    public static void main(String[] args) throws Exception {
        BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
        int m = Integer.parseInt(br.readLine().trim());
        int[] arr = new int[m];
        String[] parts = br.readLine().trim().split("\\s+");
        for (int i = 0; i < m; i++) arr[i] = Integer.parseInt(parts[i]);
        System.out.println(solve(arr));
    }

    static long solve(int[] arr) {
        n = arr.length;
        if (n < 3) return 0;                     // 凑不出三个数，条件恒真
        Arrays.sort(arr);
        a = new long[n];
        for (int i = 0; i < n; i++) a[i] = arr[i];
        pre = new long[n + 1];
        for (int i = 0; i < n; i++) pre[i + 1] = pre[i] + a[i];

        long best = prefCost(n, a[n / 2]);        // 方案一：全部改成中位数
        for (int p = 1; p < n; p++) {
            long medP = a[(p - 1) / 2];           // 前缀中位数
            long medS = a[p + (n - p - 1) / 2];    // 后缀中位数

            // 候选 1：x = 前缀中位数，y 夹到 [x+1, 2x-1]
            long loY = medP + 1;
            long hiY = (p >= 2) ? 2 * medP - 1 : Long.MAX_VALUE / 4;
            long y = Math.max(medS, loY);
            if (y > hiY) y = hiY;
            if (y >= loY) best = Math.min(best, prefCost(p, medP) + sufCost(p, y));

            // 候选 2：y = 后缀中位数，x 抬到刚好满足 2x > y
            if (p >= 2) {
                long yy = medS;
                long xx = Math.max(medP, (yy + 2) / 2);   // ceil((yy+1)/2)
                if (xx < yy) best = Math.min(best, prefCost(p, xx) + sufCost(p, yy));
            }

            // 候选 3：约束取等 y = 2x-1，F(x) = 前缀代价 + 后缀代价 是凸函数，二分找最低点
            if (p >= 2) {
                long lo = 2, hi = Math.max(2, a[n - 1]);
                while (lo < hi) {
                    long mid = (lo + hi) >>> 1;
                    long f1 = prefCost(p, mid) + sufCost(p, 2 * mid - 1);
                    long f2 = prefCost(p, mid + 1) + sufCost(p, 2 * (mid + 1) - 1);
                    if (f1 <= f2) hi = mid; else lo = mid + 1;
                }
                best = Math.min(best, prefCost(p, lo) + sufCost(p, 2 * lo - 1));
            }
        }
        return best;
    }

    /** Σ_{i<p} |a_i - x| */
    static long prefCost(int p, long x) {
        int idx = Math.min(p, lowerCount(x, 0, p));      // 前 p 个里 < x 的个数
        return x * idx - pre[idx] + (pre[p] - pre[idx]) - x * (p - idx);
    }

    /** Σ_{i>=p} |a_i - y| */
    static long sufCost(int p, long y) {
        int idx = Math.max(p, Math.min(n, lowerCount(y, 0, n)));
        return y * (idx - p) - (pre[idx] - pre[p]) + (pre[n] - pre[idx]) - y * (n - idx);
    }

    /** a[lo..hi) 中严格小于 x 的第一个下标 */
    static int lowerCount(long x, int lo, int hi) {
        int l = lo, r = hi;
        while (l < r) {
            int mid = (l + r) >>> 1;
            if (a[mid] < x) l = mid + 1; else r = mid;
        }
        return l;
    }
}
