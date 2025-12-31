#include <stdio.h>

int main(void)
{
    int a;
    float b, sum = 0.0f;
    if (scanf("%d", &a) != 1) return 0;
    for (int i = 1; i <= a; i++) {
        if (scanf("%f", &b) != 1) return 0;
        sum = sum + 1.0f / b;
    }
    sum = sum / (float)a;
    sum = 1.0f / sum;
    printf("%.2f", sum);
    return 0;
}
