#include<bits/stdc++.h>
using namespace std;
const int MAXN=1e6+5;
string s1;
int l1;
int nxt[MAXN];
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>l1>>s1;
    s1=" "+s1;
    int pre=0;
    for(int i=2;i<=l1;i++){//从2开始
        while(pre>0&&s1[pre+1]!=s1[i]) pre=nxt[pre];
        if(s1[pre+1]==s1[i]) pre++;
        nxt[i]=pre;
    }
    cout<<l1-nxt[l1];
    return 0;
}