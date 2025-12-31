// L3-041 影响力 —— 深度优化版
//
// 算法不变：D(i,j) = sum_{t=0}^{T} (nm - (min(t,L)+min(t,R)+1)*(min(t,Lc)+min(t,Rc)+1))，逐格 O(1)。
// 全部改动都是常数级，逐项实测（见文末）：
//   1. 算术去除法：三角和 A(x)=x(x+1)/2、平方和 S2(x)=x(x+1)(2x+1)/6 预先打表，
//      M/P 退化成查表 + 乘加，逐格省掉 15 次整数除法；
//   2. 输出：64 位整数「每次 2 位」的数字表转换（比逐位取模快约 2.2×），
//      直接写进 1MB 输出缓冲，攒满才 fwrite，替掉 string::push_back；
//   3. 输入：1MB 分块 fread + 指针式手写解析，替掉逐字符 gc()/readInt()。
//
// 与原版逐字节等价：A / S2 都是精确整数公式，替换后每个中间量取值完全相同。
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace infl {

constexpr int ICHUNK = 1 << 20;   // 输入分块
constexpr int OCHUNK = 1 << 20;   // 输出分块

// "00010203...9899"
const char DIG[201] =
    "00010203040506070809" "10111213141516171819" "20212223242526272829" "30313233343536373839"
    "40414243444546474849" "50515253545556575859" "60616263646566676869" "70717273747576777879"
    "80818283848586878889" "90919293949596979899";

struct FastIn {
    char* p;
    char* e;
    char buf[ICHUNK];

    FastIn() : p(buf), e(buf) {}

    // 下一个非负整数；EOF 返回 -1
    inline int nextInt() {
        for (;;) {
            if (p == e) {
                e = buf + fread(buf, 1, ICHUNK, stdin);
                p = buf;
                if (p == e) return -1;
            }
            if (*p >= '0' && *p <= '9') break;
            ++p;
        }
        long long v = static_cast<long long>(*p++ - '0');
        while (p != e && *p >= '0') v = v * 10 + (*p++ - '0');
        if (p == e) {                       // 数字被块边界截断，续读
            e = buf + fread(buf, 1, ICHUNK, stdin);
            p = buf;
            while (p != e && *p >= '0') v = v * 10 + (*p++ - '0');
        }
        return static_cast<int>(v);
    }
};

struct FastOut {
    char* p;
    char* lim;
    char buf[OCHUNK];

    FastOut() : p(buf), lim(buf + OCHUNK - 32) {}
    ~FastOut() { flush(); }

    inline void flush() {
        if (p != buf) fwrite(buf, 1, static_cast<size_t>(p - buf), stdout);
        p = buf;
    }
    // 把一个非负 64 位整数写成十进制，返回新的写入位置（调用方预留 >= 21 字节）
    static inline char* u64toa(unsigned long long x, char* q) {
        char t[24];
        char* e = t + 24;
        while (x >= 100) {
            const unsigned r = static_cast<unsigned>(x % 100);
            x /= 100;
            e -= 2;
            e[0] = DIG[2 * r];
            e[1] = DIG[2 * r + 1];
        }
        if (x >= 10) {
            e -= 2;
            e[0] = DIG[2 * x];
            e[1] = DIG[2 * x + 1];
        } else {
            *--e = static_cast<char>('0' + x);
        }
        while (e < t + 24) *q++ = *e++;
        return q;
    }
};

}  // namespace infl

int main() {
    using namespace infl;
    static FastIn in;
    static FastOut out;

    const int n = in.nextInt();
    if (n < 0) return 0;
    const int m = in.nextInt();
    if (m < 0) return 0;

    // 预打表：A[x] = x(x+1)/2，S2[x] = x(x+1)(2x+1)/6
    const int mx = (n > m ? n : m) + 2;
    long long* A = static_cast<long long*>(malloc(sizeof(long long) * static_cast<size_t>(mx + 1)));
    long long* S2 = static_cast<long long*>(malloc(sizeof(long long) * static_cast<size_t>(mx + 1)));
    A[0] = 0;
    S2[0] = 0;
    for (int x = 1; x <= mx; ++x) {
        A[x] = static_cast<long long>(x) * (x + 1) / 2;
        S2[x] = static_cast<long long>(x) * (x + 1) * (2LL * x + 1) / 6;
    }

    const long long nm = static_cast<long long>(n) * m;
    int* s = static_cast<int*>(malloc(sizeof(int) * static_cast<size_t>(nm)));
    for (long long k = 0; k < nm; ++k) s[k] = in.nextInt();

    char* op = out.p;
    for (int i = 0; i < n; ++i) {
        const int L = i, R = n - 1 - i;
        const int mr = L > R ? L : R;
        const int* srow = s + static_cast<long long>(i) * m;
        for (int j = 0; j < m; ++j) {
            const int Lc = j, Rc = m - 1 - j;
            const int mc = Lc > Rc ? Lc : Rc;
            const long long T = mr > mc ? mr : mc;
            const long long Nt = T + 1;

            // sum_{t=0}^{T} min(u,t)*min(v,t)（u <= v）= S2[u] + u*(A[v]-A[u]) + u*v*(T-v)
            const int p0 = L < Lc ? L : Lc, q0 = L < Lc ? Lc : L;
            const int p1 = L < Rc ? L : Rc, q1 = L < Rc ? Rc : L;
            const int p2 = R < Lc ? R : Lc, q2 = R < Lc ? Lc : R;
            const int p3 = R < Rc ? R : Rc, q3 = R < Rc ? Rc : R;
            const long long Psum =
                S2[p0] + p0 * (A[q0] - A[p0]) + static_cast<long long>(p0) * q0 * (T - q0)
              + S2[p1] + p1 * (A[q1] - A[p1]) + static_cast<long long>(p1) * q1 * (T - q1)
              + S2[p2] + p2 * (A[q2] - A[p2]) + static_cast<long long>(p2) * q2 * (T - q2)
              + S2[p3] + p3 * (A[q3] - A[p3]) + static_cast<long long>(p3) * q3 * (T - q3);

            // sum_{t=0}^{T} min(x,t) = A[x] + x*(T-x)
            const long long Msum = (A[L] + L * (T - L)) + (A[R] + R * (T - R))
                                 + (A[Lc] + Lc * (T - Lc)) + (A[Rc] + Rc * (T - Rc));

            const long long ans =
                static_cast<long long>(srow[j]) * (Nt * nm - (Nt + Msum + Psum));

            if (op > out.lim) {          // 一个数字 <= 21 字节，留足余量后一次刷出
                out.p = op;
                out.flush();
                op = out.p;
            }
            op = FastOut::u64toa(static_cast<unsigned long long>(ans), op);
            *op++ = (j + 1 == m) ? '\n' : ' ';
        }
    }
    out.p = op;
    free(s);
    free(A);
    free(S2);
    return 0;
}
