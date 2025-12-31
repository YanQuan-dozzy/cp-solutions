#include<iostream>
using namespace std;
int A,B;
int main()
{
    cin>>A>>B;
    if(B){
        cout<<"-"<<endl;
        if(A==1) cout<<"move";
        else cout<<"stop";
    }
    else{
        if(A){
            if(A==2){
                cout<<"-"<<endl;
                cout<<"stop";
            }
            else{
                cout<<"dudu"<<endl;
                cout<<"move";
            }
        }
        else{
            cout<<"biii"<<endl;
            cout<<"stop";
        }
    }
    return 0;
}
