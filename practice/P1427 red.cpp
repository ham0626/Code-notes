#include<bits/stdc++.h>
using namespace std;
string s1[105];
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    int n=0;
    while(cin>>s1[n]){
        int l=s1[n].size();
        if(s1[n][0]=='0'&&l==1) break;
        n++;
    }
    for(int i=n-1;i>=0;i--){
        for(int j=0;j<s1[i].size();j++) cout<<s1[i][j];
        cout<<" ";
    }
    return 0;
}