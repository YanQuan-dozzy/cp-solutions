#include <stdio.h>

int main(void) {
    int price, discount;
    double sum;
    if (scanf("%d %d", &price, &discount) != 2) return 0;
    sum = price * discount * 0.1;
    printf("%.2f", sum);
    return 0;
}
