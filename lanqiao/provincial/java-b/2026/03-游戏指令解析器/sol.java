// 蓝桥杯 2026 省赛 Java B 组 · C · 游戏指令解析器
// 算法：对每条输入串暴力统计以其为前缀的完整指令条数（n,m <= 100）；复杂度 O(n*m*L)
// 提交蓝桥杯时把类名改成 Main
import java.io.*;
import java.util.*;

public class sol {
    public static void main(String[] args) throws Exception {
        BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
        StringTokenizer st = new StringTokenizer(br.readLine());
        int n = Integer.parseInt(st.nextToken());
        int m = Integer.parseInt(st.nextToken());
        String[] dict = new String[n];
        for (int i = 0; i < n; i++) dict[i] = br.readLine().trim();

        StringBuilder sb = new StringBuilder();
        for (int q = 0; q < m; q++) {
            String s = br.readLine().trim();
            int cnt = 0;
            String hit = null;
            for (int i = 0; i < n; i++) {
                if (dict[i].startsWith(s)) {
                    cnt++;
                    if (hit == null) hit = dict[i];
                    if (cnt > 1) break;
                }
            }
            if (cnt == 0) sb.append("unknown");
            else if (cnt > 1) sb.append("ambiguous");
            else sb.append(hit);
            sb.append('\n');
        }
        System.out.print(sb);
    }
}
