#include<bits/stdc++.h>
using namespace std;
int n,ans=0x3f3f3f3f;
int s[15],b[15];
void dfs(int u,int sour,int bitt){
    if(u>n){
        ans=min(ans,abs(sour-bitt));
        if(bitt==0){
            ans=0x3f3f3f3f;
            for(int i=1;i<=n;i++){
                ans=min(ans,abs(s[i]-b[i]));
            }
        }
        return;
    }
    dfs(u+1,sour,bitt);
    dfs(u+1,sour*s[u],bitt+b[u]);
    return;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n;
    for(int i=1;i<=n;i++) cin>>s[i]>>b[i];
    dfs(1,1,0);//酸 苦
    cout<<ans;
    return 0;
}