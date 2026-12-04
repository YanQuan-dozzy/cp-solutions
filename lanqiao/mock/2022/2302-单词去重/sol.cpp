#include<bits/stdc++.h>
using namespace std;

int main(){
    unordered_map<string,int> hash;
    int n;
    cin>>n;
    for(int i=0;i<n;i++){
        string s;
        cin>>s;
        if(!hash.count(s)) {
            hash[s]++;
            cout << s << endl;
        }

    }
    return 0;
}
