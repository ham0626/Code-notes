#include<bits/stdc++.h>
using namespace std;
int v[3];
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    string s,t;
    while(cin>>t) s+=t;
    int l=s.size();
    for(int i=0;i<l;i++){
        if(s[i]==':'){
            int L=s[i-1]-'a';
            char c=s[i+2];
            if(c>='0'&&c<='9') v[L]=c-'0';
            else v[L]=v[c-'a'];
        }
    }
    cout<<v[0]<<" "<<v[1]<<" "<<v[2];
    return 0;
}