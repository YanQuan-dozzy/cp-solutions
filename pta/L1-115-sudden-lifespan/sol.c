#include <stdio.h>

int main(void) {
    int A, B;
    if (scanf("%d %d", &A, &B) != 2) return 0;
    int age = B - A;
    printf("%d\n", age);
    if (age > 250) puts("jiu ting tu ran de...");
    else if (age <= 0) puts("hai sheng ma?");
    else puts("nin tai cong ming le!");
    return 0;
}
