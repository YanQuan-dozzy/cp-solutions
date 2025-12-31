// 蓝桥杯 2023 国赛 Java B 组 · H · 游戏
// 洛谷 P12225  https://www.luogu.com.cn/problem/P12225
// 思路：两人独立均匀随机选窗口，期望可拆分 E[P-Q]=E[P]-E[Q]。
// E[P] = 所有长度 k 窗口最大值的平均，E[Q] = 所有窗口最小值的平均。
// 单调队列分别求窗口最大值、最小值，O(n)；窗口数 m=n-k+1。
// 提交蓝桥杯时把类名改成 Main
import java.io.*;
import java.util.*;

public class sol {
    public static void main(String[] args) throws Exception {
        BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
        StringTokenizer st = new StringTokenizer(br.readLine());
        int n = Integer.parseInt(st.nextToken());
        int k = Integer.parseInt(st.nextToken());
        st = new StringTokenizer(br.readLine());
        long[] a = new long[n];
        for (int i = 0; i < n; i++) a[i] = Long.parseLong(st.nextToken());

        int m = n - k + 1;

        // 窗口最大值（单调递减队列，存下标）
        long sumMax = 0;
        Deque<Integer> maxQ = new ArrayDeque<>();
        for (int i = 0; i < n; i++) {
            while (!maxQ.isEmpty() && a[maxQ.peekLast()] <= a[i]) maxQ.pollLast();
            maxQ.addLast(i);
            if (maxQ.peekFirst() <= i - k) maxQ.pollFirst();
            if (i >= k - 1) sumMax += a[maxQ.peekFirst()];
        }

        // 窗口最小值（单调递增队列）
        long sumMin = 0;
        Deque<Integer> minQ = new ArrayDeque<>();
        for (int i = 0; i < n; i++) {
            while (!minQ.isEmpty() && a[minQ.peekLast()] >= a[i]) minQ.pollLast();
            minQ.addLast(i);
            if (minQ.peekFirst() <= i - k) minQ.pollFirst();
            if (i >= k - 1) sumMin += a[minQ.peekFirst()];
        }

        double ans = (double) sumMax / m - (double) sumMin / m;
        System.out.printf("%.2f%n", ans);
    }
}
