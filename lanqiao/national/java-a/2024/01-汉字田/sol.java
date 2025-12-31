// 蓝桥杯 2024 国赛 Java A 组 · A · 汉字田（结果填空）
// 组别：Python A 组 · Java A 组；洛谷 P12276  https://www.luogu.com.cn/problem/P12276
// 算法：枚举 36 对点，把两点确定的直线归一化成 (A,B,C) 去重，再数每条线上有几个格点，恰好 2 个的计数
// 复杂度 O(36 × 9)；提交蓝桥杯时把类名改成 Main
import java.util.HashSet;

public class sol {
    public static void main(String[] args) {
        int[][] pts = new int[9][2];
        int k = 0;
        for (int x = 0; x < 3; x++)
            for (int y = 0; y < 3; y++) { pts[k][0] = x; pts[k][1] = y; k++; }

        HashSet<String> lines = new HashSet<>();
        for (int i = 0; i < 9; i++)
            for (int j = i + 1; j < 9; j++) {
                int A = pts[j][1] - pts[i][1];
                int B = pts[i][0] - pts[j][0];
                int C = -(A * pts[i][0] + B * pts[i][1]);
                int g = gcd(gcd(Math.abs(A), Math.abs(B)), Math.abs(C));
                if (g != 0) { A /= g; B /= g; C /= g; }
                if (A < 0 || (A == 0 && B < 0)) { A = -A; B = -B; C = -C; }
                lines.add(A + "," + B + "," + C);
            }

        int ans = 0;
        for (String s : lines) {
            String[] p = s.split(",");
            int A = Integer.parseInt(p[0]), B = Integer.parseInt(p[1]), C = Integer.parseInt(p[2]);
            int cnt = 0;
            for (int[] q : pts) if (A * q[0] + B * q[1] + C == 0) cnt++;
            if (cnt == 2) ans++;
        }
        System.out.println(ans);
    }

    static int gcd(int a, int b) { return b == 0 ? a : gcd(b, a % b); }
}
