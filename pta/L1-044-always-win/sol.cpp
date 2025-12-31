#include<stdio.h>
int main()
{
    int K, count = 0;
    scanf("%d", &K);
    char s1[10] = "ChuiZi", s2[10] = "JianDao", s3[10] = "Bu";
    char str[20];
    while (scanf("%s", str) != EOF)
    {
        count++;
        if (str[0] == 'C')
        {
            if (count > K)
            {
                count = 0;
                printf("%s\n", str);
            }
            else
                printf("%s\n", s3);
        }
        else if (str[0] == 'J')
        {
            if (count > K)
            {
                count = 0;
                printf("%s\n", str);
            }
            else
                printf("%s\n", s1);
        }
        else if (str[0] == 'B')
        {
            if (count > K)
            {
                count = 0;
                printf("%s\n", str);
            }
            else
                printf("%s\n", s2);
        }
        else if (str[0] == 'E')
            break;
    }
    return 0;
}
