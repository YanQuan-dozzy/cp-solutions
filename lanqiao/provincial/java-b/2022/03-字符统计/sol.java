// 蓝桥杯 2022 省赛 Java B 组 · C · 字符统计
// 算法：26 个桶统计出现次数，取最大值后按字母序输出所有达到最大值的字母；复杂度 O(|S|)
// 提交蓝桥杯时把类名改成 Main
import java.io.BufferedReader;
import java.io.InputStreamReader;

public class sol {
    public static void main(String[] args) throws Exception {
        BufferedReader br = new BufferedReader(new InputStreamReader(System.in), 1 << 16);
        int[] cnt = new int[26];
        char[] buf = new char[1 << 16];
        int n;
        while ((n = br.read(buf)) > 0) {            // 分块读，避免 10^6 长度的字符串构造
            for (int i = 0; i < n; i++) {
                char c = buf[i];
                if (c >= 'A' && c <= 'Z') cnt[c - 'A']++;
            }
        }
        int best = 0;
        for (int i = 0; i < 26; i++) best = Math.max(best, cnt[i]);
        StringBuilder sb = new StringBuilder();
        for (int i = 0; i < 26; i++) {
            if (cnt[i] == best) sb.append((char) ('A' + i));   // 字母序天然有序
        }
        System.out.println(sb);
    }
}
