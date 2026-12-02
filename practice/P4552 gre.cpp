#include<bits/stdc++.h>
using namespace std;
const int MAXN=100005;
int n;
long long num[MAXN],diff[MAXN];
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n;
    for(int i=1;i<=n;i++){
        cin>>num[i];
        if(i>=2) diff[i]=num[i]-num[i-1];
    }
    long long ansp=0,ansn=0;
    for(int i=1;i<=n;i++){
        if(diff[i]<0) ansn=ansn-diff[i];
        else if(diff[i]>0) ansp+=diff[i];
    }
    cout<<max(ansp,ansn)<<'\n';
    cout<<abs(ansn-ansp)+1;
    return 0;
}