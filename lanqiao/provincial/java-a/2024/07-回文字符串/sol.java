// 蓝桥杯 2024 省赛 Java A 组 · G · 回文字符串
// 与 2024 省赛 C/C++ C 组 H 题同题：
// T = P + S 回文 ⇔ S 切成 A+B，A 回文且 B 全是 {l,q,b}；前缀回文用 Z 函数判。
// 提交蓝桥杯时把类名改成 Main
import java.io.*;
import java.util.*;

public class sol {
    public static void main(String[] args) throws Exception {
        BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
        int T = Integer.parseInt(br.readLine().trim());
        StringBuilder out = new StringBuilder();
        while (T-- > 0) {
            String s = br.readLine().trim();
            int n = s.length();
            boolean[] sufOk = new boolean[n + 1];
            sufOk[n] = true;
            for (int i = n - 1; i >= 0; --i) {
                char c = s.charAt(i);
                sufOk[i] = sufOk[i + 1] && (c == 'l' || c == 'q' || c == 'b');
            }
            String t = s + "#" + new StringBuilder(s).reverse();
            int N = t.length();
            int[] Z = new int[N];
            int l = 0, r = 0;
            for (int i = 1; i < N; ++i) {
                if (i < r) Z[i] = Math.min(r - i, Z[i - l]);
                while (i + Z[i] < N && t.charAt(Z[i]) == t.charAt(i + Z[i])) ++Z[i];
                if (i + Z[i] > r) { l = i; r = i + Z[i]; }
            }
            boolean ok = false;
            for (int L = n; L >= 0 && !ok; --L) {
                boolean pal = (L == 0) || (Z[2 * n + 1 - L] >= L);
                if (pal && sufOk[L]) ok = true;
            }
            out.append(ok ? "Yes" : "No").append('\n');
        }
        System.out.print(out);
    }
}
