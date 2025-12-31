#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAXN 128

static long long val[MAXN];
static int lc[MAXN], rc[MAXN], par[MAXN], dep[MAXN];
static int n;

/* 值 -> 结点编号；N 很小，直接线性查找 */
static int find_idx(long long v) {
    for (int i = 0; i < n; ++i)
        if (val[i] == v) return i;
    return -1;
}

int main(void) {
    if (scanf("%d", &n) != 1) return 0;

    for (int i = 0; i < n; ++i) {
        long long x;
        if (scanf("%lld", &x) != 1) return 0;
        val[i] = x;
        lc[i] = rc[i] = par[i] = -1;
        dep[i] = 0;
        if (i == 0) continue;

        int cur = 0, p = -1;
        while (cur != -1) {
            p = cur;
            if (x < val[cur]) {
                if (lc[cur] == -1) { lc[cur] = i; break; }
                cur = lc[cur];
            } else {
                if (rc[cur] == -1) { rc[cur] = i; break; }
                cur = rc[cur];
            }
        }
        par[i] = p;
        dep[i] = dep[p] + 1;
    }

    int m;
    if (scanf("%d", &m) != 1) return 0;
    /* 吃掉 M 之后的换行 */
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) { }

    char buf[4096];
    while (m-- > 0) {
        if (fgets(buf, sizeof buf, stdin) == NULL) buf[0] = '\0';

        long long nums[8];
        int cnt = 0;
        char *q = buf;
        while (*q && cnt < 8) {
            while (*q && isspace((unsigned char)*q)) ++q;
            if (!*q) break;
            char *s = q;
            while (*q && !isspace((unsigned char)*q)) ++q;
            if (isdigit((unsigned char)s[0]) ||
                (s[0] == '-' && q - s > 1 && isdigit((unsigned char)s[1]))) {
                char save = *q;
                *q = '\0';
                nums[cnt++] = strtoll(s, NULL, 10);
                *q = save;
            }
        }

        int ok = 0;
        if (strstr(buf, "root") != NULL) {
            if (cnt >= 1) {
                int a = find_idx(nums[0]);
                if (a >= 0 && par[a] == -1) ok = 1;
            }
        } else if (strstr(buf, "siblings") != NULL) {
            if (cnt >= 2) {
                int a = find_idx(nums[0]), b = find_idx(nums[1]);
                if (a >= 0 && b >= 0 && par[a] != -1 && par[a] == par[b]) ok = 1;
            }
        } else if (strstr(buf, "parent") != NULL) {
            if (cnt >= 2) {
                int a = find_idx(nums[0]), b = find_idx(nums[1]);
                if (a >= 0 && b >= 0 && par[b] == a) ok = 1;
            }
        } else if (strstr(buf, "left child") != NULL) {
            if (cnt >= 2) {
                int a = find_idx(nums[0]), b = find_idx(nums[1]);
                if (a >= 0 && b >= 0 && lc[b] == a) ok = 1;
            }
        } else if (strstr(buf, "right child") != NULL) {
            if (cnt >= 2) {
                int a = find_idx(nums[0]), b = find_idx(nums[1]);
                if (a >= 0 && b >= 0 && rc[b] == a) ok = 1;
            }
        } else if (strstr(buf, "same level") != NULL) {
            if (cnt >= 2) {
                int a = find_idx(nums[0]), b = find_idx(nums[1]);
                if (a >= 0 && b >= 0 && dep[a] == dep[b]) ok = 1;
            }
        }

        puts(ok ? "Yes" : "No");
    }
    return 0;
}
