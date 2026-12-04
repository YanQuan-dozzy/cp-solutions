#include <iostream>
using namespace std;


int main() {
    int n = 0,day=1;
    int month[12] = { 31,28,31,30,31,30,31,31,30,31,30,31 };
    for (int i = 0; i < 12; i++)
    {
        for (int j = 1; j <= month[i]; j++)
        {
            if (day % 7 == 1 || day % 7 == 2 || j == 1 || j == 11 || j == 21 || j == 31) {
                n++;
            }
            day++;
        }

    }
    cout << n << endl;

}
