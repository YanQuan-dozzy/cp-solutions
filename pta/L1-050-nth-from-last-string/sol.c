#include <stdio.h>
#include <math.h>

int main(void) {
    static const char ch[26] = {'z', 'y', 'x', 'w', 'v', 'u', 't', 's', 'r', 'q', 'p', 'o', 'n',
                                'm', 'l', 'k', 'j', 'i', 'h', 'g', 'f', 'e', 'd', 'c', 'b', 'a'};
    char arr[64];
    int n, l, a, i;
    if (scanf("%d %d", &l, &n) != 2) return 0;
    n = n - 1;
    for (i = 0; i < l; i++) {
        a = (int)(n / pow(26, l - i - 1));
        arr[i] = ch[a];
        n = (int)(n - a * pow(26, l - i - 1));
    }
    for (i = 0; i < l; i++)
        printf("%c", arr[i]);
    return 0;
}
