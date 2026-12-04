#include <iostream>
using namespace std;
int main()
{
    int t, a, p;
    cin >> t >> a >> p;
    cout << (p - 1) * a + 1 << " " ;
    if (a * p > t)  cout << t;
    else  cout << p * a;
    return 0;
}
