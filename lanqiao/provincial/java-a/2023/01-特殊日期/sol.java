// 蓝桥杯 2023 省赛 Java A 组 · A · 特殊日期
// 算法：枚举 1900-01-01 ~ 9999-12-31 的每个日期，比较年份数位和与「月数位和 + 日数位和」；复杂度 O(天数) ≈ 3e6
// 提交蓝桥杯时把类名改成 Main
public class sol {

    static int digitSum(int x) {
        int s = 0;
        while (x > 0) { s += x % 10; x /= 10; }
        return s;
    }

    public static void main(String[] args) {
        int[] md = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
        int ans = 0;
        for (int y = 1900; y <= 9999; y++) {
            int sy = digitSum(y);
            boolean leap = (y % 400 == 0) || (y % 4 == 0 && y % 100 != 0);
            for (int m = 1; m <= 12; m++) {
                int sm = digitSum(m);
                int dmax = md[m - 1] + (m == 2 && leap ? 1 : 0);
                for (int d = 1; d <= dmax; d++)
                    if (sy == sm + digitSum(d)) ans++;
            }
        }
        System.out.println(ans);
    }
}
