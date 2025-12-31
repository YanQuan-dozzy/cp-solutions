#include <stdio.h>
#include <string.h>

static char a[1005], b[1005];

/* 复刻 C 的 int 累加（进位溢出按 32 位回绕） */
static int push_digit(int v, int d)
{
    return (int)((unsigned)v * 10u + (unsigned)d);
}

int main(void)
{
    int i = 0, c;
    while ((c = getchar()) != ' ' && c != EOF)
        if (i < (int)sizeof a - 1)
            a[i++] = (char)c;
    a[i] = '\0';

    if (!fgets(b, sizeof b, stdin))
        b[0] = '\0';
    size_t lb = strlen(b);
    while (lb > 0 && (b[lb - 1] == '\n' || b[lb - 1] == '\r'))
        b[--lb] = '\0';

    int flag = 0, flag2 = 0;
    int number1 = 0, number2 = 0;

    for (int j = 0; j < i; j++) {
        if (a[j] < '0' || a[j] > '9')
            flag = 1;
        else
            number1 = push_digit(number1, a[j] - '0');
    }
    if (number1 > 1000 || number1 < 1)
        flag = 1;

    if (flag == 1)
        printf("? + ");
    else
        printf("%d + ", number1);

    for (size_t j = 0; j < lb; j++) {
        if (b[j] < '0' || b[j] > '9')
            flag2 = 1;
        else
            number2 = push_digit(number2, b[j] - '0');
    }
    if (number2 > 1000 || number2 < 1)
        flag2 = 1;

    if (flag2 == 1)
        printf("? = ?");
    else if (flag == 0 && flag2 == 0)
        printf("%d = %d", number2, number1 + number2);
    else if (flag2 == 0 && flag == 1)
        printf("%d = ?", number2);
    return 0;
}
