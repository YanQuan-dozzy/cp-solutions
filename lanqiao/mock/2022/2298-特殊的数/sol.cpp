#include<bits/stdc++.h>
using namespace std;
int main(){
    for(int i=10;i<1000000;i++){
        int num=0;
        string str=to_string(i); 
        for(int j=0;j<str.length();j++){
            num=num*16+(str[j]-'0');
        }
        if(num%i==0){
        cout<<i;
        break;
        }
    }
}
