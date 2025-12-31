// 蓝桥杯 2025 省赛 Java C 组 · A · 偏蓝
// 算法：固定蓝分量 b，红绿各可取 0..b-1 共 b 种，答案 = Σ b²；复杂度 O(1)
// 提交蓝桥杯时把类名改成 Main
public class sol {
    public static void main(String[] args) {
        long ans = 0;
        for (int b = 0; b < 256; ++b) ans += (long) b * b;
        System.out.println(ans);   // 5559680
    }
}
