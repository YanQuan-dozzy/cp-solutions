// 蓝桥杯 2024 国赛 Java B 组 · E · 数据库
// 算法：每条被删除的 id 对应一条「INSERT 先于 DELETE」的长度为 2 的链，只插入不删除的 id
//       是长度为 1 的孤立元素。各链之间没有先后约束，合法排列数即这些不相交链的线性扩展数：
//       N! / (2! ^ p)，p 为 DELETE 语句条数；模 1e9+7 下除以 2 换成乘 2 的逆元。
// 复杂度 O(N)；提交蓝桥杯时把类名改成 Main
import java.io.*;

public class sol {
    static final long MOD = 1000000007L;

    public static void main(String[] args) throws Exception {
        BufferedReader br = new BufferedReader(new InputStreamReader(System.in));
        int N = Integer.parseInt(br.readLine().trim());
        int deleteCnt = 0;
        for (int i = 0; i < N; i++) {
            String line = br.readLine();
            if (line.startsWith("DELETE")) deleteCnt++;
        }

        long ans = 1;
        for (int i = 2; i <= N; i++) ans = ans * i % MOD;

        long inv2 = (MOD + 1) / 2; // 2 在模 1e9+7 下的逆元
        for (int i = 0; i < deleteCnt; i++) ans = ans * inv2 % MOD;

        System.out.println(ans);
    }
}
