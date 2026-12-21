#include<bits/stdc++.h>
using namespace std;
string s;
int main(){
    cin>>s;
    int num1=0,num2=0;
    int l=s.size();
    int flag1=0,flag2=0;
    for(int i=0;i<l;i++){
        if(s[i]=='('){
            flag1++;
            num1++;
        }
        if(s[i]==')'){
            if(flag1==0){
                cout<<"NO";
                return 0;
            }
            flag1--;
            num2++;
        }
    }
    if(num1!=num2) cout<<"NO";
    else cout<<"YES";
    return 0;
}