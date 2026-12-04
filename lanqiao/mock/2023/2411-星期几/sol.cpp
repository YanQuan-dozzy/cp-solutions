#include <iostream>
using namespace std;
int main()
{
    int w, n;
    cin >> w >> n;
    cout << (w - 1 + n) % 7 + 1;
    return 0;
}
