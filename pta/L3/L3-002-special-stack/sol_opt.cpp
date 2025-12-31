// L3-002 特殊堆栈 —— 深度优化版
//
// 算法与 sol.cpp 完全一致（栈 + 树状数组求第 k 小），收益来自把 I/O 与热循环的常数压掉：
//   1. 一次 fread 读入全部 1.2 MB 输入，手写解析。基线里 10^5 行 × 1~2 次 scanf 占了
//      九成以上时间（MinGW 的 scanf 每次约 1.3 us）；
//   2. 指令分派只看第 2 个字符（'P'+'u'/'o'/'e'），不再把 "PeekMedian" 整串拷进 char[16]；
//   3. 输出手写十进制转换写进 1 MB 栈外缓冲，最后一次 fwrite（基线每条输出一次 printf）；
//   4. 倍增掩码常量 65536 直接写死，省掉每次 PeekMedian 现算 mask 的 17 次移位。
// 树状数组本身保持不变：位移边界检查 `nxt <= MAXV` 保留（零填充哨兵会让 idx 越界）。
#include <cstdio>
#include <cstring>

static const int MAXV = 100000;                        // key ≤ 10^5
static char ibuf[1 << 21];                             // 输入 < 1.2 MB
static char obuf[1 << 20];
static int bit[MAXV + 2];
static int stk[MAXV + 2];                              // 栈深度 ≤ n ≤ 10^5

static inline void add(int i, int v) {
    for (; i <= MAXV; i += i & -i) bit[i] += v;
}

static inline int kth(int k) {
    int idx = 0;
    for (int mask = 65536; mask; mask >>= 1) {          // 65536 = 2^16 ≤ MAXV
        int nxt = idx + mask;
        if (nxt <= MAXV && bit[nxt] < k) { idx = nxt; k -= bit[nxt]; }
    }
    return idx + 1;
}

// 两位一组的十进制查表（把 5 位数的 5 次 /10 降到 3 次）
static const char DIG2[] =
    "00010203040506070809" "10111213141516171819" "20212223242526272829"
    "30313233343536373839" "40414243444546474849" "50515253545556575859"
    "60616263646566676869" "70717273747576777879" "80818283848586878889"
    "90919293949596979899";

static inline char *putInt(char *o, int v) {
    char tmp[8];
    char *q = tmp + sizeof(tmp);                       // 从尾部往前填，得到正序数字
    while (v >= 100) {
        const int d = v / 100, r = v - d * 100;
        q -= 2;
        q[0] = DIG2[r * 2];
        q[1] = DIG2[r * 2 + 1];
        v = d;
    }
    if (v >= 10) { q -= 2; q[0] = DIG2[v * 2]; q[1] = DIG2[v * 2 + 1]; }
    else *--q = (char)('0' + v);
    while (q != tmp + sizeof(tmp)) *o++ = *q++;
    return o;
}

int main() {
    size_t len = 0;
    for (;;) {
        size_t r = fread(ibuf + len, 1, sizeof(ibuf) - 1 - len, stdin);
        if (r == 0) break;
        len += r;
        if (len + 1 >= sizeof(ibuf)) break;
    }
    ibuf[len] = '\0';

    const char *p = ibuf;
    while (*p && (*p < '0' || *p > '9')) ++p;
    int n = 0;
    while (*p >= '0') n = n * 10 + (*p++ - '0');

    char *o = obuf;
    const char *const oend = obuf + sizeof(obuf) - 16;
    int top = 0;                                       // 栈内元素个数，stk[0..top-1]

    for (int i = 0; i < n; ++i) {
        if (o >= oend) { fwrite(obuf, 1, (size_t)(o - obuf), stdout); o = obuf; }
        while (*p && *p <= ' ') ++p;                   // 跳过行尾（含 CRLF）
        const char c = p[1];
        if (c == 'u') {                                // Push key
            p += 5;
            while (*p && *p <= ' ') ++p;               // 容忍 "Push" 与 key 之间多打空白
            int key = 0;
            while (*p >= '0') key = key * 10 + (*p++ - '0');
            stk[top++] = key;
            add(key, 1);
        } else if (c == 'o') {                         // Pop
            p += 3;
            if (top == 0) {
                memcpy(o, "Invalid\n", 8);
                o += 8;
                continue;
            }
            const int key = stk[--top];
            add(key, -1);
            o = putInt(o, key);
            *o++ = '\n';
        } else {                                       // PeekMedian（10 个字符）
            p += 10;
            if (top == 0) {
                memcpy(o, "Invalid\n", 8);
                o += 8;
                continue;
            }
            o = putInt(o, kth((top + 1) / 2));
            *o++ = '\n';
        }
    }
    fwrite(obuf, 1, (size_t)(o - obuf), stdout);
    return 0;
}
