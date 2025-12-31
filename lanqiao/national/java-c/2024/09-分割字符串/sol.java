// 蓝桥杯 2024 国赛 Java C 组 · I · 分割字符串
// 算法：段长 ≤ 5，用「字母集合掩码」做状态。
//       前向 f[i][len]：前缀 S[0,i) 能合法分割且最后一段是 S[i-len,i)；
//       后向 b[j][len]：后缀 S[j,n) 能合法分割且第一段是 S[j,j+len)；
//       一段 S[i,j) 能出现在某个合法分割里 ⟺ 前向可达、后向可达、且与左右邻居字母集合不相交；
//       没出现过的 1..5 长子串即答案。复杂度 O(25n)
// 提交蓝桥杯时把类名改成 Main
import java.io.BufferedReader;
import java.io.InputStreamReader;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.HashSet;
import java.util.List;

public class sol {
    static final int MAXL = 5;

    public static void main(String[] args) throws Exception {
        BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
        String s = br.readLine().trim();
        int n = s.length();

        // maskEnd[i][len]：S[i-len, i) 的字母集合；maskStart[j][len]：S[j, j+len) 的字母集合
        int[][] maskEnd = new int[n + 1][MAXL + 1];
        int[][] maskStart = new int[n + 1][MAXL + 1];
        for (int i = 1; i <= n; i++) {
            int m = 0;
            for (int len = 1; len <= MAXL && len <= i; len++) {
                m |= 1 << (s.charAt(i - len) - 'a');
                maskEnd[i][len] = m;
            }
        }
        for (int j = 0; j < n; j++) {
            int m = 0;
            for (int len = 1; len <= MAXL && j + len <= n; len++) {
                m |= 1 << (s.charAt(j + len - 1) - 'a');
                maskStart[j][len] = m;
            }
        }

        boolean[][] f = new boolean[n + 1][MAXL + 1];
        for (int i = 1; i <= n; i++)
            for (int len = 1; len <= MAXL && len <= i; len++) {
                if (i == len) { f[i][len] = true; continue; }
                for (int l2 = 1; l2 <= MAXL && l2 <= i - len; l2++)
                    if (f[i - len][l2] && (maskEnd[i - len][l2] & maskEnd[i][len]) == 0) { f[i][len] = true; break; }
            }

        boolean[][] b = new boolean[n + 1][MAXL + 1];
        for (int j = n - 1; j >= 0; j--)
            for (int len = 1; len <= MAXL && j + len <= n; len++) {
                if (j + len == n) { b[j][len] = true; continue; }
                for (int l2 = 1; l2 <= MAXL && j + len + l2 <= n; l2++)
                    if (b[j + len][l2] && (maskStart[j][len] & maskStart[j + len][l2]) == 0) { b[j][len] = true; break; }
            }

        HashSet<String> all = new HashSet<>();    // S 的全部 1..5 长子串
        HashSet<String> used = new HashSet<>();   // 至少出现在一种合法分割里的子串
        for (int i = 0; i < n; i++)
            for (int len = 1; len <= MAXL && i + len <= n; len++) {
                int j = i + len, piece = maskStart[i][len];
                String sub = s.substring(i, j);
                all.add(sub);

                boolean leftOk = (i == 0);
                if (!leftOk)
                    for (int l1 = 1; l1 <= MAXL && l1 <= i; l1++)
                        if (f[i][l1] && (maskEnd[i][l1] & piece) == 0) { leftOk = true; break; }
                if (!leftOk) continue;

                boolean rightOk = (j == n);
                if (!rightOk)
                    for (int l2 = 1; l2 <= MAXL && j + l2 <= n; l2++)
                        if (b[j][l2] && (piece & maskStart[j][l2]) == 0) { rightOk = true; break; }
                if (rightOk) used.add(sub);
            }

        List<String> rest = new ArrayList<>();
        for (String t : all) if (!used.contains(t)) rest.add(t);
        String[] ans = rest.toArray(new String[0]);
        Arrays.sort(ans);

        StringBuilder sb = new StringBuilder();
        sb.append(ans.length).append('\n');
        for (String t : ans) sb.append(t).append('\n');
        System.out.print(sb);
    }
}
