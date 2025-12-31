// 蓝桥杯 2024 省赛 Java A 组 · D · 回文数组
// 与 2024 省赛 C/C++ C 组 E 题同题。
// 只看对称差 d_i = a_i - a_{n+1-i}；按符号分段，段内贪心用 carry 配对不同位置的操作。
// 提交蓝桥杯时把类名改成 Main
import java.io.*;

public class sol {
    static StreamTokenizer in;
    static long next() throws IOException { in.nextToken(); return (long) in.nval; }

    public static void main(String[] args) throws Exception {
        in = new StreamTokenizer(new BufferedInputStream(System.in));
        int n = (int) next();
        long[] a = new long[n + 1];
        for (int i = 1; i <= n; ++i) a[i] = next();

        int m = n / 2;
        long[] d = new long[m + 1];
        for (int i = 1; i <= m; ++i) d[i] = a[i] - a[n + 1 - i];

        long ans = 0;
        int i = 1;
        while (i <= m) {
            if (d[i] == 0) { ++i; continue; }
            boolean pos = d[i] > 0;
            long total = 0, carry = 0, matched = 0;
            int j = i;
            while (j <= m && d[j] != 0 && (d[j] > 0) == pos) {
                long x = Math.abs(d[j]);
                total += x;
                long take = Math.min(carry, x);
                matched += take;
                carry = x - take;
                ++j;
            }
            ans += total - matched;
            i = j;
        }
        System.out.println(ans);
    }
}
