// 蓝桥杯 2022 省赛 Java B 组 · B · 山
// 算法：枚举回文数的前一半（前缀必须单调不减），拼出回文后落在区间内就计数；复杂度 O(10^5 · 位数)
// 提交蓝桥杯时把类名改成 Main
public class sol {
    public static void main(String[] args) throws Exception {
        final long LO = 2022L, HI = 2022222022L;
        int cnt = 0;
        for (int len = 1; len <= 10; len++) {
            int half = (len + 1) / 2;                       // 回文前一半的位数
            int from = (int) Math.pow(10, half - 1);
            int to = (int) Math.pow(10, half);
            for (int x = from; x < to; x++) {
                String s = Integer.toString(x);
                if (!nonDecreasing(s)) continue;            // 前半段单调不减
                StringBuilder sb = new StringBuilder(s).reverse();
                String p = (len % 2 == 0) ? s + sb : s + sb.substring(1);
                long v = Long.parseLong(p);                 // 回文构造，必然左右对称
                if (v >= LO && v <= HI) cnt++;
            }
        }
        System.out.println(cnt);
    }

    // 前缀（也就是回文的前半段）是否单调不减
    static boolean nonDecreasing(String s) {
        for (int i = 0; i + 1 < s.length(); i++) {
            if (s.charAt(i) > s.charAt(i + 1)) return false;
        }
        return true;
    }
}
