// 蓝桥杯 2023 国赛 Java A 组 · B · 残缺的数字（结果填空）
// 组别：Python A 组 · Java A 组
// 洛谷 P10984  https://www.luogu.com.cn/problem/P10984
// 提交蓝桥杯时把类名改成 Main
//
// 思路：坏掉的灯管只会"少亮"，所以一个观测状态码一定是真实数字状态码的子集。
//      对每一位统计"有多少个数字的状态码是观测码的超集"，18 位互相独立，答案即 18 个计数之积。
//      例题自检：1011111 → {6,8} 2 种，1110011 → {8,9} 2 种，乘积 4，与题面一致。
// 复杂度：O(18×10)。
// 答案：254016000
import java.io.*;

public class sol {
    // 数字 0~9 的七段码状态码，按 ABCDEFG 顺序，1 表示点亮
    static final String[] CODE = {
        "1111110", "0110000", "1101101", "1111001", "0110011",
        "1011011", "1011111", "1110000", "1111111", "1111011"
    };

    // 18 个显示器给出的观测状态码（高位到低位）
    static final String[] OBS = {
        "0000011", "1001011", "0000001", "0100001", "0101011", "0110110",
        "1111111", "0010110", "0101001", "0010110", "1011100", "0100110",
        "1010000", "0010011", "0001111", "0101101", "0110101", "1101010"
    };

    public static void main(String[] args) {
        long ans = 1;
        for (String obs : OBS) {
            int cnt = 0;
            for (int d = 0; d < 10; d++) {
                if (isSuperset(CODE[d], obs)) cnt++;   // 超集才是可能的数字
            }
            ans *= cnt;                                 // 乘法原理
        }
        System.out.println(ans);
    }

    /** a 是否为 b 的超集：b 中亮着的灯管 a 也必须亮 */
    static boolean isSuperset(String a, String b) {
        for (int i = 0; i < 7; i++) {
            if (b.charAt(i) == '1' && a.charAt(i) == '0') return false;
        }
        return true;
    }
}
