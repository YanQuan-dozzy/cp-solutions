#include <iostream>
#include <vector>
using namespace std;

// 计算整数 x 的持续性
int persistence(long long x) {
    int steps = 0;

    while (x >= 10) {
        long long product = 1;

        while (x > 0) {
            product *= x % 10;
            x /= 10;
        }

        x = product;
        ++steps;
    }

    return steps;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long a, b;
    cin >> a >> b;

    int maxPersistence = -1;
    vector<long long> answer;

    for (long long x = a; x <= b; ++x) {
        int p = persistence(x);

        if (p > maxPersistence) {
            maxPersistence = p;
            answer.clear();
            answer.push_back(x);
        } else if (p == maxPersistence) {
            answer.push_back(x);
        }
    }

    cout << maxPersistence << '\n';

    for (int i = 0; i < (int)answer.size(); ++i) {
        if (i > 0) cout << ' ';
        cout << answer[i];
    }
    cout << '\n';

    return 0;
}
