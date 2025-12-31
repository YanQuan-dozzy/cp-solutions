#include <stdio.h>

int main(void) {
    int K, count = 0;
    if (scanf("%d", &K) != 1) return 0;
    const char *s1 = "ChuiZi";
    const char *s2 = "JianDao";
    const char *s3 = "Bu";
    char str[20];
    while (scanf("%s", str) != EOF) {
        count++;
        if (str[0] == 'C') {
            if (count > K) {
                count = 0;
                printf("%s\n", str);
            } else
                printf("%s\n", s3);
        } else if (str[0] == 'J') {
            if (count > K) {
                count = 0;
                printf("%s\n", str);
            } else
                printf("%s\n", s1);
        } else if (str[0] == 'B') {
            if (count > K) {
                count = 0;
                printf("%s\n", str);
            } else
                printf("%s\n", s2);
        } else if (str[0] == 'E')
            break;
    }
    return 0;
}
