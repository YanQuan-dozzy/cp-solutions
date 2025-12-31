// 蓝桥杯 2024 省赛 Java B 组 · H · 拼十字
// 算法：按长度升序处理，用 3 棵树状数组（按颜色）统计「已处理且宽度更大」的矩形数；复杂度 O(N log W)
// 提交蓝桥杯时把类名改成 Main
import java.io.*;
import java.util.*;

public class sol {
    static final int MOD = 1000000007;
    static int MAXW = 100002;

    static class BIT {
        int[] t = new int[MAXW + 2];
        void add(int i, int v) { for (; i <= MAXW; i += i & -i) t[i] += v; }
        int sum(int i) { int s = 0; for (; i > 0; i -= i & -i) s += t[i]; return s; }
    }

    public static void main(String[] args) throws Exception {
        StreamTokenizer in = new StreamTokenizer(new BufferedInputStream(System.in));
        in.nextToken();
        int N = (int) in.nval;
        int[] l = new int[N], w = new int[N], c = new int[N];
        Integer[] ord = new Integer[N];
        for (int i = 0; i < N; i++) {
            in.nextToken(); l[i] = (int) in.nval;
            in.nextToken(); w[i] = (int) in.nval;
            in.nextToken(); c[i] = (int) in.nval;
            ord[i] = i;
        }
        Arrays.sort(ord, (a, b) -> Integer.compare(l[a], l[b]));

        BIT[] bit = new BIT[3];
        for (int k = 0; k < 3; k++) bit[k] = new BIT();
        int[] totalCnt = new int[3];
        long ans = 0;
        int i = 0;
        while (i < N) {
            int j = i;
            while (j < N && l[ord[j]] == l[ord[i]]) j++;   // 同一长度为一组，组内不计对
            for (int k = i; k < j; k++) {
                int id = ord[k];
                int greaterAll = 0, greaterSame = 0;
                for (int col = 0; col < 3; col++) {
                    int g = totalCnt[col] - bit[col].sum(w[id]);
                    greaterAll += g;
                    if (col == c[id]) greaterSame = g;
                }
                ans = (ans + greaterAll - greaterSame) % MOD;
            }
            for (int k = i; k < j; k++) {
                int id = ord[k];
                bit[c[id]].add(w[id], 1);
                totalCnt[c[id]]++;
            }
            i = j;
        }
        System.out.print(ans % MOD);
    }
}
