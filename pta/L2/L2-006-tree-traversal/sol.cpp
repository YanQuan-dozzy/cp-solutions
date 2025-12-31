#include <bits/stdc++.h>
using namespace std;
int n; vector<int> post, ino;
struct Node{ int v; Node *l,*r; Node(int x):v(x),l(0),r(0){} };
Node* build(int pl,int pr,int il,int ir){
  if(pl>pr) return 0;
  int root=post[pr];
  int k=il; while(ino[k]!=root) k++;
  int leftLen=k-il;
  Node* node=new Node(root);
  node->l=build(pl,pl+leftLen-1,il,k-1);
  node->r=build(pl+leftLen,pr-1,k+1,ir);
  return node;
}
int main(){
  if(!(cin>>n)) return 0;
  post.resize(n); ino.resize(n);
  for(int i=0;i<n;i++) cin>>post[i];
  for(int i=0;i<n;i++) cin>>ino[i];
  Node* root=build(0,n-1,0,n-1);
  queue<Node*> q; q.push(root); bool first=true;
  while(!q.empty()){ Node* u=q.front(); q.pop(); if(!first) cout<<' '; first=false; cout<<u->v; if(u->l)q.push(u->l); if(u->r)q.push(u->r); }
  cout<<endl;
  return 0;
}
