// 蓝桥杯 2024 国赛 Java A 组 · H · 粉刷匠小蓝
// 洛谷 P12291  https://www.luogu.com.cn/problem/P12291
// 题意：a_i=1 的墙必须刷蓝，a_i=0 保持白色；刷某面蓝墙时，它右侧已经刷蓝的墙数必须为偶数。
//       求合法刷墙顺序（a_i=1 的墙的排列）数，模 1e9+7。
// 算法：从右往左构造排列。已放好 cnt 面右侧蓝墙时，插入当前蓝墙，
//       左侧（即在它之前刷的右侧墙）个数必须是偶数，可选空位为 floor(cnt/2)+1。
// 复杂度 O(n)；提交蓝桥杯时把类名改成 Main
import java.io.BufferedReader;
import java.io.InputStreamReader;
import java.util.StringTokenizer;

public class sol {
    static final long MOD = 1000000007L;

    public static void main(String[] args) throws Exception {
        BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
        int n = Integer.parseInt(br.readLine().trim());
        StringTokenizer st = new StringTokenizer(br.readLine());

        int[] a = new int[n];
        for (int i = 0; i < n; i++) a[i] = Integer.parseInt(st.nextToken());

        long ans = 1;
        int cnt = 0;  // 已经放好的右侧蓝墙数
        for (int i = n - 1; i >= 0; i--) {
            if (a[i] == 1) {
                // 插入位置左侧有 k 个已放元素，k 必须为偶数：k=0,2,...,2*floor(cnt/2)
                ans = ans * (cnt / 2 + 1) % MOD;
                cnt++;
            }
            // a_i=0 的墙永不刷漆，不进入顺序
        }
        System.out.println(ans);
    }
}
