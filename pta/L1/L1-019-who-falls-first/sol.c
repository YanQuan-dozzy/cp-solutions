#include <stdio.h>

int main(void)
{
    int A, B, l;
    if (scanf("%d %d", &A, &B) != 2)
        return 0;
    if (scanf("%d", &l) != 1)
        return 0;

    int x = 0, y = 0;
    for (int i = 0; i < l; i++) {
        int a1, a2, b1, b2;
        scanf("%d %d %d %d", &a1, &a2, &b1, &b2);
        if (a2 == a1 + b1 && b2 != a1 + b1) {
            x++;
            if (x == A + 1) {
                printf("A\n%d", y);
                break;
            }
        }
        if (b2 == a1 + b1 && a2 != a1 + b1) {
            y++;
            if (y == B + 1) {
                printf("B\n%d", x);
                break;
            }
        }
    }
    return 0;
}
