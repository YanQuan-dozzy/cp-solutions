// 蓝桥杯 2025 省赛 Java C 组 · B · 2025
// 算法：重排后能含 2025 ⇔ 数位中至少 1 个 0、2 个 2、1 个 5，逐数统计；复杂度 O(X log X)
// 提交蓝桥杯时把类名改成 Main
public class sol {
    public static void main(String[] args) {
        long ans = 0;
        for (int x = 1; x <= 20250412; ++x) {
            int c0 = 0, c2 = 0, c5 = 0;
            for (int t = x; t > 0; t /= 10) {
                int d = t % 10;
                if (d == 0) ++c0;
                else if (d == 2) ++c2;
                else if (d == 5) ++c5;
            }
            if (c0 >= 1 && c2 >= 2 && c5 >= 1) ++ans;
        }
        System.out.println(ans);   // 506754
    }
}
