#include <bits/stdc++.h>
using namespace std;

int main() {
    int A, B;
    if (!(cin >> A >> B)) return 0;
    int age = B - A;
    cout << age << '\n';
    if (age > 250) cout << "jiu ting tu ran de...\n";
    else if (age <= 0) cout << "hai sheng ma?\n";
    else cout << "nin tai cong ming le!\n";
    return 0;
}
