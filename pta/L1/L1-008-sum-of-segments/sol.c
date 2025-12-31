#include <stdio.h>

int main(void)
{
    int a, b;
    if (scanf("%d %d", &a, &b) != 2)
        return 0;

    int count = 0;
    long long sum = 0;
    for (int i = a; i <= b; i++) {
        count++;
        printf("%5d", i);
        sum += i;
        if (count % 5 == 0 && i != b)
            printf("\n");
    }
    printf("\nSum = %lld", sum);
    return 0;
}
