#include<bits/stdc++.h>
using namespace std;
string s;
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>s;
    int l=s.size();
    if(s[0]=='0'&&l==1){
        cout<<"0";
        return 0;
    }
    if(s[0]=='-'){
        cout<<"-";
        int flag=0;
        for(int i=l-1;i>=1;i--){
            if(s[i]=='0'&&flag==0) continue;
            else if(s[i]!='0'&&flag==0){
                flag=1;
                cout<<s[i];
            }
            else cout<<s[i];
        }
    }
    else{
        int flag=0;
        for(int i=l-1;i>=0;i--){
            if(s[i]=='0'&&flag==0) continue;
            else if(s[i]!='0'&&flag==0){
                flag=1;
                cout<<s[i];
            }
            else cout<<s[i];
        }
    }
    return 0;
}