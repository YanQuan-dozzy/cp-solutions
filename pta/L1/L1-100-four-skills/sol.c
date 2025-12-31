#include <stdio.h>

int main(void) {
    int numStudent, numSkill, sum = 0, x;
    if (scanf("%d %d", &numStudent, &numSkill) != 2) return 0;
    for (int i = 0; i < numSkill; i++) {
        scanf("%d", &x);
        sum += x;
    }
    if (sum / numStudent < numSkill - 1) printf("0");
    else if (sum / numStudent == numSkill - 1) printf("%d", sum % numStudent);
    else printf("%d", numStudent);
    return 0;
}
