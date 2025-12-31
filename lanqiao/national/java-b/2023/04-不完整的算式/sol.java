// 蓝桥杯 2023 国赛 Java B 组 · D · 不完整的算式
// 洛谷 P12219  https://www.luogu.com.cn/problem/P12219
// 思路：按 '=' 分成左侧 A op B 与右侧 C。先判断被擦掉的是 op、A、B 还是 C：
//  - op 被擦：左侧形如 A ? B，枚举 + - * / 四种运算，等式成立者即为答案；
//  - 数被擦：按已知运算做逆运算求出被擦掉的数；整除按题目口径做整数除法。
// 输入保证合法且有唯一解。复杂度 O(1)。
// 提交蓝桥杯时把类名改成 Main
import java.io.*;
import java.util.regex.Pattern;

public class sol {
    public static void main(String[] args) throws Exception {
        BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
        String s = br.readLine().trim();

        int eq = s.indexOf('=');
        String left = s.substring(0, eq);
        String right = s.substring(eq + 1);

        // 在左侧找已知运算符
        char op = 0;
        for (char c : left.toCharArray()) {
            if (c == '+' || c == '-' || c == '*' || c == '/') { op = c; break; }
        }

        if (op == 0) {
            // 运算符被擦掉：左侧为 A ? B
            int q = left.indexOf('?');
            long A = Long.parseLong(left.substring(0, q));
            long B = Long.parseLong(left.substring(q + 1));
            long C = Long.parseLong(right);
            char[] ops = {'+', '-', '*', '/'};
            for (char o : ops) {
                if (apply(A, o, B) == C) { System.out.println(o); return; }
            }
            return;
        }

        String[] lp = left.split(Pattern.quote(String.valueOf(op)));
        String As = lp[0], Bs = lp[1];

        if (right.equals("?")) {
            // C 被擦掉
            long A = Long.parseLong(As), B = Long.parseLong(Bs);
            System.out.println(apply(A, op, B));
        } else if (As.equals("?")) {
            // A 被擦掉
            long B = Long.parseLong(Bs), C = Long.parseLong(right);
            System.out.println(solveFirst(op, B, C));
        } else {
            // B 被擦掉
            long A = Long.parseLong(As), C = Long.parseLong(right);
            System.out.println(solveSecond(op, A, C));
        }
    }

    /** 计算 A op B，除法为整数整除（数均非负） */
    static long apply(long A, char op, long B) {
        switch (op) {
            case '+': return A + B;
            case '-': return A - B;
            case '*': return A * B;
            case '/': return A / B;
        }
        return 0;
    }

    /** 已知 op、B、C，求满足 A op B = C 的 A */
    static long solveFirst(char op, long B, long C) {
        switch (op) {
            case '+': return C - B;
            case '-': return B + C;
            case '*': return C / B;
            case '/': return B * C;
        }
        return 0;
    }

    /** 已知 op、A、C，求满足 A op B = C 的 B */
    static long solveSecond(char op, long A, long C) {
        switch (op) {
            case '+': return C - A;
            case '-': return A - C;
            case '*': return C / A;
            case '/': return A / C;
        }
        return 0;
    }
}
