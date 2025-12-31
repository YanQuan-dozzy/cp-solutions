#include<stdio.h>
#include<string.h>
 
int main() {
    char s[55];
    scanf("%s", s);
    int len = strlen(s);                //求串长度
    int i, cnt;
    double p1, p2;
    p1 = p2 = 1.0;               //初始化为1.0
    if (s[0] == '-')               //如果是负数
        p1 = 1.5;
    if ((s[len - 1] - '0') % 2 == 0)                //看尾数是否是2的倍数
        p2 = 2.0;
    for (i = cnt = 0; s[i]; i++)
        if (s[i] == '2')                //统计2的个数
            cnt++; 
    if (p1 == 1.0)                //如果不是负数，则数字位数就是字符串长度
        printf("%.2f%%", 1.0 * cnt / len * p1 * p2 * 100);                //用%%来输出%
    else                             //是负数的话，则数字位数是字符串位数减一
        printf("%.2f%%", 1.0 * cnt / (len - 1) * p1 * p2 * 100);
 
    return 0;
}
