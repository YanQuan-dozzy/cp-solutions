/* L2-019 悄悄关注：关注名单排序二分，按点赞数筛出悄悄关注对象 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define IDLEN 16

static char (*followed)[IDLEN];
static int fn;
static char (*likeId)[IDLEN];
static int *likeCnt;

static int cmpStr(const void *pa, const void *pb) {
    return strcmp((const char *)pa, (const char *)pb);
}

static int cmpIdx(const void *pa, const void *pb) {
    int a = *(const int *)pa, b = *(const int *)pb;
    return strcmp(likeId[a], likeId[b]);
}

int main(void) {
    int N;
    if (scanf("%d", &N) != 1) return 0;

    followed = (char(*)[IDLEN])malloc(sizeof(char[IDLEN]) * (size_t)(N > 0 ? N : 1));
    fn = N;
    for (int i = 0; i < N; ++i) scanf("%15s", followed[i]);
    qsort(followed, (size_t)fn, IDLEN, cmpStr);

    int M;
    scanf("%d", &M);

    likeId = (char(*)[IDLEN])malloc(sizeof(char[IDLEN]) * (size_t)(M > 0 ? M : 1));
    likeCnt = (int *)malloc(sizeof(int) * (size_t)(M > 0 ? M : 1));
    long long total = 0;
    for (int i = 0; i < M; ++i) {
        scanf("%15s %d", likeId[i], &likeCnt[i]);
        total += likeCnt[i];
    }

    int *cand = (int *)malloc(sizeof(int) * (size_t)(M > 0 ? M : 1));
    int cn = 0;
    for (int i = 0; i < M; ++i) {
        if (1LL * likeCnt[i] * M > total &&
            bsearch(likeId[i], followed, (size_t)fn, IDLEN, cmpStr) == NULL) {
            cand[cn++] = i;
        }
    }

    if (cn == 0) {
        printf("Bing Mei You\n");
    } else {
        qsort(cand, (size_t)cn, sizeof(int), cmpIdx);
        for (int i = 0; i < cn; ++i) printf("%s\n", likeId[cand[i]]);
    }
    return 0;
}
