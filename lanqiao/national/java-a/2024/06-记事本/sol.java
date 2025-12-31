// 蓝桥杯 2024 国赛 Java A 组 · F · 记事本
// 组别：Python A 组 · Java A 组；洛谷 P12281  https://www.luogu.com.cn/problem/P12281
// 算法：字符串 + 光标下标模拟编辑器。insert 在光标处插入；nh/nl 左右移动光标；
//       dnh/dnl 分别向左/右删除 n 个字符。复杂度 O(T · |text|)
// 提交蓝桥杯时把类名改成 Main
import java.io.BufferedReader;
import java.io.InputStreamReader;

public class sol {

    public static void main(String[] args) throws Exception {
        BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
        int T = Integer.parseInt(br.readLine().trim());
        StringBuilder text = new StringBuilder();
        int cur = 0;  // 光标位置（插入点下标，0..len）

        for (int t = 0; t < T; t++) {
            String line = br.readLine();

            if (line.startsWith("insert ")) {
                int q1 = line.indexOf('"');
                int q2 = line.lastIndexOf('"');
                String ins = line.substring(q1 + 1, q2);
                text.insert(cur, ins);
                cur += ins.length();
                continue;
            }

            boolean del = line.charAt(0) == 'd';
            int p = del ? 1 : 0;
            int num = 0;
            while (p < line.length() && Character.isDigit(line.charAt(p))) {
                num = num * 10 + (line.charAt(p) - '0');
                p++;
            }
            char dir = line.charAt(p);

            if (dir == 'h') {  // 向左
                if (del) {
                    int l = Math.max(0, cur - num);
                    text.delete(l, cur);
                    cur = l;
                } else {
                    cur = Math.max(0, cur - num);
                }
            } else {           // 'l' 向右
                if (del) {
                    int r = Math.min(text.length(), cur + num);
                    text.delete(cur, r);
                } else {
                    cur = Math.min(text.length(), cur + num);
                }
            }
        }

        System.out.println(text);
    }
}
