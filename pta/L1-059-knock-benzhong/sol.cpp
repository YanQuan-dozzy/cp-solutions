#include <iostream>
#include <string>
#include <vector>
#include <sstream>
using namespace std;

// 判断一个拼音（可能带逗号或句号）是否以 "ong" 结尾
bool endsWithOng(string word) {
    if (!word.empty() && (word.back() == ',' || word.back() == '.')) {
        word.pop_back();
    }
    return word.size() >= 3 && word.substr(word.size() - 3) == "ong";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    cin.ignore();  // 消耗第一行剩余换行符

    while (n--) {
        string line;
        getline(cin, line);

        stringstream ss(line);
        vector<string> words;
        string word;

        while (ss >> word) {
            words.push_back(word);
        }

        // 找到上半句最后一个拼音（带逗号）
        int commaPos = -1;
        for (int i = 0; i < (int)words.size(); ++i) {
            if (words[i].back() == ',') {
                commaPos = i;
                break;
            }
        }

        if (commaPos == -1 || !endsWithOng(words[commaPos]) ||
            !endsWithOng(words.back())) {
            cout << "Skipped\n";
            continue;
        }

        // 保留最后三个拼音之前的所有内容，再替换为 qiao ben zhong.
        for (int i = 0; i < (int)words.size() - 3; ++i) {
            if (i > 0) cout << ' ';
            cout << words[i];
        }
        cout << " qiao ben zhong.\n";
    }

    return 0;
}
