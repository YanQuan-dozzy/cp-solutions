// 蓝桥杯 2023 省赛 Java A 组 · J · 反异或 01 串
// 算法：答案 = T 中 1 的个数 - max{回文子串 P 中 1 的个数 / 2}（奇数长度回文中心必须是 0，反异或后中心恒为 0）；
//       用 Manacher 求所有回文半径，前缀和统计 1 的个数；复杂度 O(|T|)
// 提交蓝桥杯时把类名改成 Main
import java.io.BufferedInputStream;
import java.io.IOException;

public class sol {

    public static void main(String[] args) throws Exception {
        String s = readString();
        int n = s.length();
        char[] c = s.toCharArray();

        int[] pre = new int[n + 1];
        for (int i = 0; i < n; i++) pre[i + 1] = pre[i] + (c[i] == '1' ? 1 : 0);

        int[] d1 = new int[n];        // 奇数回文半径（含中心）
        for (int i = 0, l = 0, r = -1; i < n; i++) {
            int k = (i > r) ? 1 : Math.min(d1[l + r - i], r - i + 1);
            while (i - k >= 0 && i + k < n && c[i - k] == c[i + k]) k++;
            d1[i] = k--;
            if (i + k > r) { l = i - k; r = i + k; }
        }
        int[] d2 = new int[n];        // 偶数回文半径（以 i-1,i 之间为中心）
        for (int i = 0, l = 0, r = -1; i < n; i++) {
            int k = (i > r) ? 0 : Math.min(d2[l + r - i + 1], r - i + 1);
            while (i - k - 1 >= 0 && i + k < n && c[i - k - 1] == c[i + k]) k++;
            d2[i] = k--;
            if (i + k > r) { l = i - k - 1; r = i + k; }
        }

        int best = 0;
        for (int i = 0; i < n; i++) {
            if (c[i] == '0') {                              // 奇数回文中心必须是 0
                int l = i - d1[i] + 1, r = i + d1[i] - 1;
                best = Math.max(best, (pre[r + 1] - pre[l]) / 2);
            }
            if (d2[i] > 0) {
                int l = i - d2[i], r = i + d2[i] - 1;
                best = Math.max(best, (pre[r + 1] - pre[l]) / 2);
            }
        }
        StringBuilder sb = new StringBuilder();
        sb.append(pre[n] - best).append('\n');
        System.out.print(sb);
    }

    static String readString() throws IOException {
        BufferedInputStream in = new BufferedInputStream(System.in);
        byte[] buf = new byte[1 << 16];
        StringBuilder sb = new StringBuilder();
        int len;
        while ((len = in.read(buf)) > 0)
            for (int i = 0; i < len; i++) {
                int ch = buf[i];
                if (ch == '0' || ch == '1') sb.append((char) ch);
            }
        return sb.toString();
    }
}
