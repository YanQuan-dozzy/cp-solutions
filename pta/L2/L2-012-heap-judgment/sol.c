/* L2-012 关于堆的判断：小顶堆建堆 + 哈希定位 + 逐行解析判断 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXN 1005

static int heap_[MAXN];
static int N;

static int *hk, *hv, hcap;

static void hinit(int cap) {
    hcap = 1;
    while (hcap < cap * 4) hcap <<= 1;
    hk = (int *)malloc(sizeof(int) * (size_t)hcap);
    hv = (int *)malloc(sizeof(int) * (size_t)hcap);
    for (int i = 0; i < hcap; ++i) hk[i] = -1;
}

static unsigned hashInt(int x) {
    unsigned u = (unsigned)x;
    u ^= u >> 16;
    u *= 0x7feb352du;
    u ^= u >> 15;
    return u;
}

static void hput(int key, int val) {
    unsigned h = hashInt(key) & (unsigned)(hcap - 1);
    while (hk[h] != -1 && hk[h] != key) h = (h + 1) & (unsigned)(hcap - 1);
    hk[h] = key;
    hv[h] = val;
}

static int hget(int key) {
    unsigned h = hashInt(key) & (unsigned)(hcap - 1);
    while (hk[h] != -1) {
        if (hk[h] == key) return hv[h];
        h = (h + 1) & (unsigned)(hcap - 1);
    }
    return 0;
}

int main(void) {
    int M;
    if (scanf("%d %d", &N, &M) != 2) return 0;

    for (int i = 0; i < N; ++i) {
        int x;
        scanf("%d", &x);
        heap_[++heap_[0]] = x;
        int idx = heap_[0];
        while (idx > 1 && heap_[idx] < heap_[idx / 2]) {
            int t = heap_[idx];
            heap_[idx] = heap_[idx / 2];
            heap_[idx / 2] = t;
            idx /= 2;
        }
    }

    hinit(N);
    for (int i = 1; i <= N; ++i) hput(heap_[i], i);

    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }

    static char line[4096], buf[4096];
    for (int qi = 0; qi < M; ++qi) {
        if (!fgets(line, sizeof(line), stdin)) break;
        memcpy(buf, line, sizeof(buf));

        int nums[4], nc = 0;
        for (char *p = strtok(buf, " \t\r\n"); p; p = strtok(NULL, " \t\r\n")) {
            if ((p[0] >= '0' && p[0] <= '9') ||
                (p[0] == '-' && p[1] >= '0' && p[1] <= '9')) {
                if (nc < 4) nums[nc++] = atoi(p);
            }
        }

        int ok = 0;
        int x = nc > 0 ? nums[0] : 0;
        if (strstr(line, "root")) {
            ok = (hget(x) == 1);
        } else if (strstr(line, "siblings")) {
            int y = nums[1];
            int px = hget(x), py = hget(y);
            ok = (px != 1 && py != 1 && px / 2 == py / 2);
        } else if (strstr(line, "parent")) {
            int y = nums[1];
            ok = (hget(x) == hget(y) / 2);
        } else if (strstr(line, "child")) {
            int y = nums[1];
            ok = (hget(x) / 2 == hget(y));
        }
        putchar(ok ? 'T' : 'F');
        putchar('\n');
    }
    return 0;
}
