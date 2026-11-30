#include <cstdio>
#include <vector>
using namespace std;

int n;
vector<int> bitArr;

void update(int i) {                 // insert value i
    for (; i <= n; i += i & (-i)) bitArr[i]++;
}

long long query(int i) {             // count of inserted values in [1..i]
    long long s = 0;
    for (; i > 0; i -= i & (-i)) s += bitArr[i];
    return s;
}

int main() {
    if (scanf("%d", &n) != 1) return 0;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) scanf("%d", &a[i]);

    vector<long long> L(n + 1, 0), R(n + 1, 0);

    // L[j] = number of indices i < j with a[i] > a[j]
    bitArr.assign(n + 1, 0);
    for (int j = 1; j <= n; j++) {
        L[j] = (long long)(j - 1) - query(a[j]);
        update(a[j]);
    }

    // R[j] = number of indices k > j with a[k] < a[j]
    bitArr.assign(n + 1, 0);
    for (int j = n; j >= 1; j--) {
        R[j] = query(a[j] - 1);
        update(a[j]);
    }

    // every triple i<j<k with a[i]>a[j]>a[k] has a unique middle j
    long long ans = 0;
    for (int j = 1; j <= n; j++) ans += L[j] * R[j];
    printf("%lld\n", ans);
    return 0;
}
