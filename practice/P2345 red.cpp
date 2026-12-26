#include<bits/stdc++.h>
using namespace std;
int n;
int pos[20005],voi[20005];
long long ans;
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n;
    for(int i=1;i<=n;i++) cin>>voi[i]>>pos[i];
    for(int i=1;i<=n;i++){
        for(int j=1;j<i;j++){
            ans+=max(voi[i],voi[j])*abs(pos[i]-pos[j]);
        }
    }
    cout<<ans;
    return 0;
}