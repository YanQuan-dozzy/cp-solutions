#include <stdio.h>

int main(void) {
    int pa, pb, p1, p2, p3;
    if (scanf("%d %d", &pa, &pb) != 2) return 0;
    if (scanf("%d %d %d", &p1, &p2, &p3) != 3) return 0;

    int cnt = p1 + p2 + p3;   /* 投给 b 的评委票数 */
    if (pa > pb && cnt != 3)
        printf("The winner is a: %d + %d", pa, 3 - cnt);
    else
        printf("The winner is b: %d + %d", pb, cnt);
    return 0;
}
