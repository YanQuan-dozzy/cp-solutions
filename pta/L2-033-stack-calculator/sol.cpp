#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    stack<long long> numbers;
    stack<char> ops;

    for (int i = 0; i < N; ++i) {
        long long x;
        cin >> x;
        numbers.push(x);
    }

    for (int i = 0; i < N - 1; ++i) {
        char op;
        cin >> op;
        ops.push(op);
    }

    while (!ops.empty()) {
        long long n1 = numbers.top(); numbers.pop();
        long long n2 = numbers.top(); numbers.pop();
        char op = ops.top(); ops.pop();

        if (op == '/' && n1 == 0) {
            cout << "ERROR: " << n2 << "/0\n";
            return 0;
        }

        long long result = 0;
        if (op == '+') result = n2 + n1;
        else if (op == '-') result = n2 - n1;
        else if (op == '*') result = n2 * n1;
        else result = n2 / n1;

        numbers.push(result);
    }

    cout << numbers.top() << '\n';
    return 0;
}
