#include <iostream>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int ra, ca;
    cin >> ra >> ca;
    vector<vector<long long>> A(ra, vector<long long>(ca));
    for (int i = 0; i < ra; ++i)
        for (int j = 0; j < ca; ++j)
            cin >> A[i][j];

    int rb, cb;
    cin >> rb >> cb;
    vector<vector<long long>> B(rb, vector<long long>(cb));
    for (int i = 0; i < rb; ++i)
        for (int j = 0; j < cb; ++j)
            cin >> B[i][j];

    if (ca != rb) {
        cout << "Error: " << ca << " != " << rb << '\n';
        return 0;
    }

    vector<vector<long long>> C(ra, vector<long long>(cb, 0));

    for (int i = 0; i < ra; ++i) {
        for (int k = 0; k < ca; ++k) {
            for (int j = 0; j < cb; ++j) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }

    cout << ra << ' ' << cb << '\n';
    for (int i = 0; i < ra; ++i) {
        for (int j = 0; j < cb; ++j) {
            if (j > 0) cout << ' ';
            cout << C[i][j];
        }
        cout << '\n';
    }

    return 0;
}
