// 蓝桥杯 2023 国赛 Java B 组 · I · 非对称二叉树
// 洛谷 P12223  https://www.luogu.com.cn/problem/P12223
// 思路：树形计数 DP。f[c][h] 表示含 c 个结点、高度为 h 的合法（非对称）二叉树个数。
// 枚举根的左子树结点数 L、右子树结点数 R=c-1-L，及左右子树高度 lh、rh：
// 若 max(lh,rh) ≥ k·min(lh,rh)，则根结点满足条件，整棵树高度为 max(lh,rh)+1，
// 方案数累加 f[L][lh]·f[R][rh]。空树高度记为 0，f[0][0]=1。
// 复杂度 O(n^4) 量级（n≤35），计数用 long。
// 提交蓝桥杯时把类名改成 Main
import java.io.*;
import java.util.*;

public class sol {
    public static void main(String[] args) throws Exception {
        BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
        StringTokenizer st = new StringTokenizer(br.readLine());
        int n = Integer.parseInt(st.nextToken());
        int k = Integer.parseInt(st.nextToken());

        long[][] f = new long[n + 1][n + 1];
        f[0][0] = 1;
        if (n >= 1) f[1][1] = 1;

        for (int c = 2; c <= n; c++) {
            for (int L = 0; L < c; L++) {
                int R = c - 1 - L;
                for (int lh = 0; lh <= L; lh++) {
                    if (f[L][lh] == 0) continue;
                    for (int rh = 0; rh <= R; rh++) {
                        if (f[R][rh] == 0) continue;
                        int hi = Math.max(lh, rh);
                        int lo = Math.min(lh, rh);
                        if (hi >= k * lo) {
                            f[c][hi + 1] += f[L][lh] * f[R][rh];
                        }
                    }
                }
            }
        }

        long ans = 0;
        for (int h = 0; h <= n; h++) ans += f[n][h];
        System.out.println(ans);
    }
}
