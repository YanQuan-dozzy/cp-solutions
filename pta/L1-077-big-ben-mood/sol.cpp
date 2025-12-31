#include <bits/stdc++.h>
using namespace std;

int main() {
    int mood[24];
    for (int i = 0; i < 24; ++i)
        if (scanf("%d", &mood[i]) != 1) return 0;
    int t;
    while (scanf("%d", &t) == 1 && t >= 0 && t <= 23)
        printf("%d %s\n", mood[t], mood[t] > 50 ? "Yes" : "No");
    return 0;
}
