#include<bits/stdc++.h>
using namespace std;
int n;
int fa[1000005];
int find(int x){
    if(x==fa[x]) return x;
    else return fa[x]=find(fa[x]);
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n;
    for(int i=1;i<=n;i++) fa[i]=i;
    for(int i=1;i<=n;i++){
        int x;
        cin>>x;
        fa[find(i)]=find(x);
    }
    int ans=0;
    for(int i=1;i<=n;i++){
        if(fa[i]==i) ans++;
    }
    cout<<ans;
    return 0;
}