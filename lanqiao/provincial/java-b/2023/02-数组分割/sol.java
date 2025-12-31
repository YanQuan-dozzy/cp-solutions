// 蓝桥杯 2023 省赛 Java B 组 · B · 数组分割
// 选子集 R1，要求 R1 与补集 R2 的元素和都是偶数。
// 记奇数个数 o、元素总数 n：
//   o 为奇数 -> 总和为奇，无解 0；
//   o == 0   -> 任意子集都行，2^n；
//   o >= 2 偶 -> 总和为偶时奇数和为偶的子集恰占一半，2^(n-1)。
// 提交蓝桥杯时把类名改成 Main
import java.io.*;

public class sol {
    static final long MOD = 1000000007L;

    public static void main(String[] args) throws Exception {
        StreamTokenizer in = new StreamTokenizer(new BufferedInputStream(System.in));
        in.nextToken();
        int T = (int) in.nval;
        StringBuilder sb = new StringBuilder();
        // 预处理 2 的幂
        int MAXN = 100005;
        long[] pw = new long[MAXN];
        pw[0] = 1;
        for (int i = 1; i < MAXN; ++i) pw[i] = pw[i - 1] * 2 % MOD;
        while (T-- > 0) {
            in.nextToken();
            int n = (int) in.nval;
            int odd = 0;
            for (int i = 0; i < n; ++i) {
                in.nextToken();
                long x = (long) in.nval;
                if ((x & 1) == 1) ++odd;
            }
            long ans;
            if ((odd & 1) == 1) ans = 0;
            else if (odd == 0) ans = pw[n];
            else ans = pw[n - 1];
            sb.append(ans).append('\n');
        }
        System.out.print(sb);
    }
}
