#include <stdio.h>

/* 行/列标记只需要 0/1，用字节数组代替 std::set（n,m 可达 1e5，数组分配在堆上） */
int main(void)
{
    long long n, m;
    int q;
    if (scanf("%lld %lld %d", &n, &m, &q) != 3) return 0;

    long long r = 0, c = 0;
    static unsigned char rows[1000005], cols[1000005];

    while (q-- > 0) {
        int t, col;
        if (scanf("%d %d", &t, &col) != 2) return 0;
        if (t == 0) {
            if (!rows[col]) {
                rows[col] = 1;
                r++;
            }
        } else {
            if (!cols[col]) {
                cols[col] = 1;
                c++;
            }
        }
    }

    long long dangerous = r * m + c * n - r * c;
    long long safe = n * m - dangerous;

    printf("%lld\n", safe);
    return 0;
}
