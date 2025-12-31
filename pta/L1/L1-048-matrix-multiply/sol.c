#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int ra, ca, rb, cb;
    if (scanf("%d %d", &ra, &ca) != 2) return 0;
    long long *A = (long long *)malloc(sizeof(long long) * (size_t)ra * (size_t)ca + 1);
    for (int i = 0; i < ra; ++i)
        for (int j = 0; j < ca; ++j)
            scanf("%lld", &A[(size_t)i * ca + j]);

    if (scanf("%d %d", &rb, &cb) != 2) return 0;
    long long *B = (long long *)malloc(sizeof(long long) * (size_t)rb * (size_t)cb + 1);
    for (int i = 0; i < rb; ++i)
        for (int j = 0; j < cb; ++j)
            scanf("%lld", &B[(size_t)i * cb + j]);

    if (ca != rb) {
        printf("Error: %d != %d\n", ca, rb);
        free(A);
        free(B);
        return 0;
    }

    long long *C = (long long *)calloc((size_t)ra * (size_t)cb + 1, sizeof(long long));
    for (int i = 0; i < ra; ++i)
        for (int k = 0; k < ca; ++k) {
            long long aik = A[(size_t)i * ca + k];
            for (int j = 0; j < cb; ++j)
                C[(size_t)i * cb + j] += aik * B[(size_t)k * cb + j];
        }

    printf("%d %d\n", ra, cb);
    for (int i = 0; i < ra; ++i) {
        for (int j = 0; j < cb; ++j) {
            if (j > 0) putchar(' ');
            printf("%lld", C[(size_t)i * cb + j]);
        }
        putchar('\n');
    }
    free(A);
    free(B);
    free(C);
    return 0;
}
