// 蓝桥杯 2026 省赛 Java C 组 · B · 调皮的橘猫
// 算法：按十进制位数分段统计 1..X 的贴纸总数 f(X)，答案为 f(R) − f(2026)；复杂度 O(log X)
// 提交蓝桥杯时把类名改成 Main
public class sol {
    // 编号 1..x 一共贴了多少张三字符贴纸
    static long stickers(long x) {
        long total = 0;
        long low = 1;                       // 当前位数段的最小值 10^(len-1)
        for (int len = 1; low <= x; ++len) {
            long high = Math.min(x, low * 10 - 1);
            total += (high - low + 1) * len;
            low *= 10;
        }
        return total;
    }

    public static void main(String[] args) {
        final long R = 2026041221046202L;   // 最后一个完好的盲盒编号
        final long BAD = 2026;              // 被咬坏的前 2026 个
        System.out.println(stickers(R) - stickers(BAD));
    }
}
