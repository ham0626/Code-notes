#include<bits/stdc++.h>
using namespace std;
int n;
int fa[1100005],num[100005];
//fa[x]记x被占用后下一个可用数在哪
int find(int x){
    if(fa[x]==x) return fa[x];
    else return fa[x]=find(fa[x]);
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n;
    for(int i=1;i<=n;i++) cin>>num[i];
    for(int i=1;i<=1100004;i++) fa[i]=i;
    for(int i=1;i<=n;i++){
        int v=find(num[i]);
        num[i]=v;
        fa[num[i]]=find(num[i]+1);
    }
    for(int i=1;i<=n;i++) cout<<num[i]<<" ";
    return 0;
}