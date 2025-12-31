// 蓝桥杯 2026 省赛 Java A 组 · A · 罐头编号
// 算法：「不含 0 的数」按位数分段后与 9 进制一一对应（每位加 1 的偏置），逐段扣掉整段个数再转 9 进制；复杂度 O(log n)
// 提交蓝桥杯时把类名改成 Main
public class sol {
    public static void main(String[] args) throws Exception {
        long n = 1234567890321L;      // 第 n 罐
        long block = 9;               // 当前位数共有 9^len 个合法编号
        int len = 1;
        while (n > block) {           // 扣掉所有更短的位数段
            n -= block;
            block *= 9;
            ++len;
        }
        // 段内第 n 个（1 起）：把 n-1 写成 len 位的 9 进制，每一位再加 1
        char[] s = new char[len];
        long x = n - 1;
        for (int i = len - 1; i >= 0; --i) {
            s[i] = (char) ('1' + x % 9);
            x /= 9;
        }
        System.out.println(new String(s));
    }
}
