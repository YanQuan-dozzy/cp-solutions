// 蓝桥杯 2024 省赛 Java B 组 · E · 最优分组
// 算法：枚举 N 的每个约数 K，算期望 E(K)=N/K·(1+K·(1-(1-p)^K))，取最小值（并列取最小 K）；复杂度 O(√N)
// 提交蓝桥杯时把类名改成 Main
import java.io.*;

public class sol {
    public static void main(String[] args) throws Exception {
        BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
        int n = Integer.parseInt(br.readLine().trim());
        double p = Double.parseDouble(br.readLine().trim());

        // 约数筛出后升序枚举，保证并列时取到最小的 K
        int bestK = 1;
        double bestE = n;                       // K = 1 时每只宠物一次检测，共 n 支
        for (int k = 2; k <= n; k++) {
            if (n % k != 0) continue;
            double neg = Math.pow(1.0 - p, k);  // 一组 K 只全部阴性的概率
            double e = (double) n / k * (1.0 + k * (1.0 - neg));
            if (e < bestE - 1e-9 * Math.max(1.0, Math.abs(bestE))) {
                bestE = e;
                bestK = k;
            }
        }
        System.out.print(bestK);
    }
}
