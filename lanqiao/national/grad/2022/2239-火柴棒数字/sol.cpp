//#include <iostream>
#include <bits/stdc++.h>
using namespace std;

int a[11] = {0,6,2,5,5,4,5,6,3,7,6};

string com(const string& s1, const string& s2) {
    if (s1.length() > s2.length()) return s1;
    if (s1.length() < s2.length()) return s2;
    return max(s1, s2);
}


int main() {
    vector<string> dp(301, "#");
    dp[0] = "";
    for (int i = 10; i >= 1; i--) {
        for (int k = 1; k <= 10; k++) {
            for (int j = 300; j >= a[i]; j--) {
                if (dp[j - a[i]] == "#") continue;
                string cand = dp[j - a[i]] + char('0' + (i - 1));
                dp[j] = com(dp[j], cand);
            }
        }
    }
    cout << dp[300] << endl;
}
