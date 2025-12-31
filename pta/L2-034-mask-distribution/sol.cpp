#include<bits/stdc++.h>
using namespace std;
struct patient{ 
    string name,id,time;//姓名，身份证号，申请时间
    int heal,order;//身体情况，列表中出现顺序   
}a;
map<string,int>card;//绑定身份证号和可申请的日期
vector<patient>v;
map<string,string>law;//绑定身份证号和姓名
vector<string>mm;//记录有相关症状的人
bool cmp(patient c,patient d){//排序方式
    if(c.time!=d.time) return c.time<d.time;//先比时间
    else return c.order<d.order;//在比在列表中出现顺序
}
int check(string w)//判断身份证是否合法
{
    for(int t=0;t<18;t++){
        if(!isdigit(w[t]))return 0;
    }
    return 1;
}
int main()
{
   int day,p,rep,peo;
   cin>>day>>p;
    for(int t=1;t<=day;t++){
        cin>>rep>>peo;
        for(int j=1;j<=rep;j++){
          cin>>a.name>>a.id>>a.heal>>a.time; 
          a.order=j;
          if(a.id.length()==18&&check(a.id)){//判断身份证是否合法
              if(a.heal&&find(mm.begin(),mm.end(),a.id)==mm.end()){
                  law[a.id]=a.name;
                  mm.push_back(a.id);
              }
              v.push_back(a);
          }
        }
        sort(v.begin(),v.end(),cmp);//排序
        for(auto j:v){
            if(peo==0) break;//口罩以发完
            if(card.find(j.id)==card.end()||card[j.id]<=t){
                cout<<j.name<<" "<<j.id<<endl;
                card[j.id]=t+p+1;//更新可申请日期          
                --peo;
            }
        }
        v.clear();//清空
    }
    for(auto j:mm)cout<<law[j]<<" "<<j<<endl;
}
