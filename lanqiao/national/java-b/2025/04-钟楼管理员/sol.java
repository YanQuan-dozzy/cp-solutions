// 蓝桥杯 2025 国赛 Java B 组 · D · 钟楼管理员
// 算法：K 次 ±1 拨动后的净位移 d 满足 |d|≤K 且 d≡K (mod 2)，在模 N 的表盘上去重。
//       N 为奇数时绕一圈奇偶性被翻破，可达 min(N, K+1) 个位置；
//       N 为偶数时只剩与起点同奇偶的一半位置，可达 min(N/2, K+1) 个位置。
// 复杂度 O(T)；提交蓝桥杯时把类名改成 Main
import java.io.BufferedReader;
import java.io.IOException;
import java.io.InputStreamReader;
import java.util.StringTokenizer;

public class sol {
    public static void main(String[] args) throws IOException {
        BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
        StringTokenizer st = new StringTokenizer(br.readLine());
        int T = Integer.parseInt(st.nextToken());
        StringBuilder sb = new StringBuilder();
        for (int i = 0; i < T; i++) {
            st = new StringTokenizer(br.readLine());
            long N = Long.parseLong(st.nextToken());
            long K = Long.parseLong(st.nextToken());
            long ans = (N % 2 == 1) ? Math.min(N, K + 1) : Math.min(N / 2, K + 1);
            sb.append(ans).append('\n');
        }
        System.out.print(sb);
    }
}
