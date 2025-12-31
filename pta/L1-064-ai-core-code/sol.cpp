#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    if (!(cin >> n)) return 0;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    while (n--) {
        string s;
        getline(cin, s);
        cout << s << "\n";

        size_t b = s.find_first_not_of(' ');
        size_t e = s.find_last_not_of(' ');
        string t = (b == string::npos) ? "" : s.substr(b, e - b + 1);

        string c;
        for (char ch : t)
            if (!(ch == ' ' && !c.empty() && c.back() == ' ')) c += ch;

        string d;
        for (size_t i = 0; i < c.size(); ++i) {
            if (c[i] == ' ' && i + 1 < c.size() && !isalnum((unsigned char)c[i + 1])) continue;
            d += c[i];
        }

        for (char &ch : d) {
            if (ch == '?') ch = '!';
            else if (ch != 'I' && ch >= 'A' && ch <= 'Z') ch = char(ch - 'A' + 'a');
        }

        string r = regex_replace(d, regex("\\bcan you\\b"), "\x01");
        r = regex_replace(r, regex("\\bcould you\\b"), "\x02");
        r = regex_replace(r, regex("\\bI\\b"), "you");
        r = regex_replace(r, regex("\\bme\\b"), "you");
        r = regex_replace(r, regex("\x01"), "I can");
        r = regex_replace(r, regex("\x02"), "I could");

        cout << "AI: " << r << "\n";
    }
    return 0;
}
