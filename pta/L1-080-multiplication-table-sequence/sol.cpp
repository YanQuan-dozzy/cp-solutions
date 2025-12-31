#include <iostream>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int a1, a2, n;
    cin >> a1 >> a2 >> n;

    vector<int> seq;
    seq.push_back(a1);
    seq.push_back(a2);

    for (int i = 0; (int)seq.size() < n; ++i) {
        int product = seq[i] * seq[i + 1];

        if (product < 10) {
            seq.push_back(product);
        } else {
            seq.push_back(product / 10);
            seq.push_back(product % 10);
        }
    }

    for (int i = 0; i < n; ++i) {
        if (i > 0) cout << ' ';
        cout << seq[i];
    }
    cout << '\n';

    return 0;
}
