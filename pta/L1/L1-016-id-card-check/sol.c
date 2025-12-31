#include <stdio.h>

int main(void)
{
    static const int weight[17] = {7, 9, 10, 5, 8, 4, 2, 1, 6, 3,
                                   7, 9, 10, 5, 8, 4, 2};
    static const char check[11] = {'1', '0', 'X', '9', '8', '7', '6',
                                   '5', '4', '3', '2'};

    int n;
    if (scanf("%d", &n) != 1)
        return 0;

    int printed = 0;
    char s[32];
    for (int i = 0; i < n; i++) {
        scanf("%s", s);
        int sum = 0;
        for (int j = 0; j < 17; j++)
            sum += (s[j] - '0') * weight[j];
        if (check[sum % 11] != s[17]) {
            printf("%s\n", s);
            printed = 1;
        }
    }
    if (!printed)
        printf("All passed");
    return 0;
}
