// 蓝桥杯 2025 省赛 Java B 组 · A · 逃离高塔
// 算法：枚举 1..2025，统计立方数个位为 3 的个数（等价于 i 的个位为 7）；复杂度 O(2025)
// 提交蓝桥杯时把类名改成 Main
public class sol {
    public static void main(String[] args) throws Exception {
        int cnt = 0;
        for (int i = 1; i <= 2025; i++) {
            long c = (long) i * i * i;
            if (c % 10 == 3) cnt++;
        }
        StringBuilder sb = new StringBuilder();
        sb.append(cnt).append('\n');
        System.out.print(sb);
    }
}
