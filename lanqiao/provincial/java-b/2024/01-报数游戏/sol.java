// 蓝桥杯 2024 省赛 Java B 组 · A · 报数游戏
// 算法：周期 120（lcm(20,24)）内恰有 10 个合法数，按 120 分块定位；复杂度 O(1)
// 提交蓝桥杯时把类名改成 Main
public class sol {
    public static void main(String[] args) throws Exception {
        // 第 k 个被报出的数
        long k = 202420242024L;
        // 每个周期（长度 120）内报出 10 个数，offset 为周期内的相对位置
        int[] offset = {20, 24, 40, 48, 60, 72, 80, 96, 100, 120};
        long block = (k - 1) / 10;          // 完整周期个数（0 基）
        int idx = (int) ((k - 1) % 10);     // 周期内第几个（0 基）
        long ans = block * 120L + offset[idx];
        System.out.print(ans);
    }
}
