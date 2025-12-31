#include <stdio.h>

int main(void) {
    int T, S, t;
    if (scanf("%d %d %d", &T, &S, &t) != 3) return 0;
    if (T >= 35 && t >= 33) {
        if (S == 1) printf("Bu Tie\n%d\n", T);
        else printf("Shi Nei\n%d\n", T);
    } else {
        if (S == 1) printf("Bu Re\n%d\n", t);
        else printf("Shu Shi\n%d\n", t);
    }
    return 0;
}
