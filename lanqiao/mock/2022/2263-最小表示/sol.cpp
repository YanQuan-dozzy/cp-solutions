#include <iostream>
#include <string>
using namespace std;

int main() {
    string s;
    cin>>s;
    int len = s.size();
    int minIndex = 0;  // 最小下标的起始值设为0
    for (int start = 1; start < len; ++start) {
        int idx1 = minIndex, idx2 = start;
        int steps = 0;
        while (steps < len) {
            if (s[idx1] < s[idx2]) {
              break;
            }else if (s[idx1] > s[idx2]) {
              minIndex = start;
              break;
            } 
            idx1 = (idx1 + (s[idx1] - 'A' + 1)) % len;
            idx2 = (idx2 + (s[idx2] - 'A' + 1)) % len;
            steps++;
        }
    }
    cout<<minIndex<<endl;
    return 0;
}
