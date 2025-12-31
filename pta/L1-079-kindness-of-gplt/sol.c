#include <stdio.h>
#include <stdlib.h>

static int arr[1000005];

int main(void)
{
    int N, i, score, max = 0, min = 1000000;
    if (scanf("%d", &N) != 1) return 0;
    for (i = 0; i < N; i++) {
        if (scanf("%d", &score) != 1) return 0;
        if (score > max) max = score;
        if (score < min) min = score;
        arr[score]++;
    }
    printf("%d %d\n%d %d\n", min, arr[min], max, arr[max]);
    return 0;
}
