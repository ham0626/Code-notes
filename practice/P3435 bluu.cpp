#include<bits/stdc++.h>
using namespace std;
int k;
string s;
int nxt[1000005];
//i-nxt[i]得到的是最小周期
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>k>>s;
    s=" "+s;
    int pre=0;
    for(int i=2;i<=k;i++){
        while(pre>0&&s[i]!=s[pre+1]) pre=nxt[pre];
        if(s[i]==s[pre+1]) pre++;
        nxt[i]=pre;
    }
    long long ans=0;
    pre=0;
    for(int i=1;i<=k;i++){
        int t=i;
        while(nxt[t]) t=nxt[t];
        if(t!=i) nxt[i]=t;//保证有最短非空border
        ans+=i-t;//长度-最短border
    }
    cout<<ans;
    return 0;
}