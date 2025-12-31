// 蓝桥杯 2026 省赛 Java A 组 · B · 间歇性发射
// 算法：k=2t 与 2t+1 的 floor(k/2) 相同，同属周期 t；t 的奇偶决定这两个 k 是否工作。
//       每个完整周期贡献 2t^(2t+1)=1，只需数周期个数并按奇偶异或 1，末尾不足一对时单独补；复杂度 O(1)
// 提交蓝桥杯时把类名改成 Main
public class sol {
    public static void main(String[] args) throws Exception {
        final long A = 12345678901235L;
        final long M = 98765432109874L;
        final long S = 20260411L;

        long T = M / 2;                 // k 的 floor(k/2) 最大值
        long cntT = 0;                  // 与 A 同奇偶、且落在 [A, T] 内的 t 的个数
        if (A <= T) {
            long first = A;                                   // t=A 自身就与 A 同奇偶
            long last = (T % 2 == A % 2) ? T : T - 1;
            if (first <= last) cntT = (last - first) / 2 + 1;
        }
        // 最后一个 t 只有 2t 在范围内（2t+1 > M）时，它是「残缺」的一对
        boolean tailPartial = (2 * T + 1 > M) && (T % 2 == A % 2);
        long full = cntT - (tailPartial && cntT > 0 ? 1 : 0);

        long ans = S;
        if (full % 2 == 1) ans ^= 1;                 // 完整对：2t^(2t+1) = 1
        if (tailPartial && cntT > 0) ans ^= 2 * T;    // 残缺对：只异或 2t
        System.out.println(ans);                      // 98765445405960
    }
}
