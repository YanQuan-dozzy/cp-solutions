// 蓝桥杯 2025 省赛 Java B 组 · B · 消失的蓝宝
// 算法：中国剩余定理（扩展欧几里得求逆元），解 N ≡ -A (mod B)、N ≡ -B (mod A)；复杂度 O(log min(A,B))
// 提交蓝桥杯时把类名改成 Main
public class sol {
    // 返回 {g, x, y} 使 a*x + b*y = g = gcd(a, b)
    static long[] extgcd(long a, long b) {
        if (b == 0) return new long[]{a, 1, 0};
        long[] r = extgcd(b, a % b);
        return new long[]{r[0], r[2], r[1] - (a / b) * r[2]};
    }

    public static void main(String[] args) throws Exception {
        long A = 20250412L;   // 第十六届省赛日期
        long B = 20240413L;   // 第十五届省赛日期

        // 条件一：N + A ≡ 0 (mod B)  <=>  N ≡ -A (mod B)
        long r1 = ((-A) % B + B) % B;                 // N = r1 + k*B
        // 条件二：N + B ≡ 0 (mod A)  <=>  k*B ≡ -B - r1 (mod A)
        long inv = ((extgcd(B % A, A)[1] % A) + A) % A;   // B 在模 A 下的逆元（gcd(A,B)=1）
        long rhs = ((-B - r1) % A + A) % A;
        long k = rhs % A * inv % A;

        long N = r1 + k * B;
        StringBuilder sb = new StringBuilder();
        sb.append(N).append('\n');
        System.out.print(sb);
    }
}
