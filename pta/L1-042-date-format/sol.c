#include <stdio.h>

int main(void) {
    int year, month, day;
    if (scanf("%d-%d-%d", &month, &day, &year) != 3) return 0;
    printf("%04d-%02d-%02d\n", year, month, day);
    return 0;
}
