// 蓝桥杯 2025 国赛 Java B 组 · C · 答题数量
// 算法：统计两人答案相同的题数 same；朋友共答对 M 题，两人都答对最多 min(same,M) 题；
//       不同答案的题里恰有一人答对，小蓝答对题数 = both + (N-same) - (M-both)
// 复杂度 O(N)；提交蓝桥杯时把类名改成 Main
import java.io.BufferedReader;
import java.io.IOException;
import java.io.InputStreamReader;
import java.util.StringTokenizer;

public class sol {
    public static void main(String[] args) throws IOException {
        BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
        StringTokenizer st = new StringTokenizer(br.readLine());
        int n = Integer.parseInt(st.nextToken());
        int m = Integer.parseInt(st.nextToken());
        String s = br.readLine().trim();
        String t = br.readLine().trim();

        int same = 0;
        for (int i = 0; i < n; i++) {
            if (s.charAt(i) == t.charAt(i)) same++;
        }
        long both = Math.min(same, m);
        long ans = both + (n - same) - (m - both);
        System.out.println(ans);
    }
}
