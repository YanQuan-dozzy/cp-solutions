#include <iostream>
using namespace std;
int main()
{
    double t, c, s, n;
    cin >> t >> c >> s;
    n = t / c;
    cout <<  long ((s - c) * n);
    return 0;
}
