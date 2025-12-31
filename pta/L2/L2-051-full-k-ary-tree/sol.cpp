#include <bits/stdc++.h>
using namespace std;
const int N = 100000;
int n,k;
vector<vector<int>> tree(N+1);
void printtree(int start){
    for(auto x:tree[start]){
        cout << " " << x ;
        if(tree[x].size() != 0){ 
            printtree(x);
        }
    }
 
}
 
int main(){
    cin >>n;
    int node,start;
    for(int i=1;i<=n;i++){
        cin >> node;
        if(node == 0){
            start = i;
        }
        tree[node].push_back(i);
    }
    bool treejudge = true;
    k = tree[start].size();
    for(int i=1;i<=n;i++){
        //cout << tree[i].size() << endl;
        if(tree[i].size() != 0 && tree[i].size() != k)
            treejudge = false;
    }
    if(treejudge == true){
        cout << k << " yes" << endl;
    }
    else{
        cout<< k << " no" << endl;
    }
 
    cout << start;
    printtree(start);
}
