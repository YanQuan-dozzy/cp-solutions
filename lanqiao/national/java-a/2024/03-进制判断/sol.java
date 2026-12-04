// 蓝桥杯 2024 国赛 Java A 组 · C · 进制判断
// 洛谷 P12287  https://www.luogu.com.cn/problem/P12287
// 题意：字符串 A_i 分别按 2/4/8/16 进制解释，合法且值 ≤ B_i 的解释若唯一则输出该值，否则输出 -1。
// 算法：枚举四种进制，先校验数位合法性，再逐位计算数值（一旦超过 B_i 即截断），用集合去重判唯一性。
// 复杂度 O(n · 4 · |A_i|)；提交蓝桥杯时把类名改成 Main
import java.io.BufferedReader;
import java.io.InputStreamReader;
import java.util.HashSet;
import java.util.Set;
import java.util.StringTokenizer;

public class sol {
    static int digitValue(char c) {
        if (c >= '0' && c <= '9') return c - '0';
        return c - 'A' + 10;
    }

    static boolean validDigit(String s, int base) {
        for (char c : s.toCharArray()) {
            if (digitValue(c) >= base) return false;
        }
        return true;
    }

    public static void main(String[] args) throws Exception {
        BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
        int n = Integer.parseInt(br.readLine().trim());
        int[] bases = {2, 4, 8, 16};
        StringBuilder out = new StringBuilder();

        for (int q = 0; q < n; q++) {
            StringTokenizer st = new StringTokenizer(br.readLine());
            String s = st.nextToken();
            long B = Long.parseLong(st.nextToken());

            long found = -1;
            int ways = 0;
            for (int base : bases) {
                if (!validDigit(s, base)) continue;
                long val = 0;
                boolean overflow = false;
                for (char c : s.toCharArray()) {
                    int d = digitValue(c);
                    // val*base + d > B 则直接判溢出，避免 long 回绕
                    if (val > (B - d) / base) { overflow = true; break; }
                    val = val * base + d;
                }
                if (!overflow) { ways++; found = val; }
            }

            // 按「进制个数」判唯一：不同进制算出同一个值也算多种可能
            if (ways == 1) out.append(found);
            else out.append(-1);
            out.append('\n');
        }
        System.out.print(out);
    }
}
