#include<bits/stdc++.h>
using namespace std;
int n,m,k;
int fa[200005];
unordered_map<string,int> id;
int find(int x){
    if(fa[x]==x) return fa[x];
    else return fa[x]=find(fa[x]);
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n>>m;
    for(int i=1;i<=n;i++){
        string s; 
        cin>>s;
        id[s]=i;            
    }
    for(int i=1;i<=n;i++) fa[i]=i;
    for(int i=1;i<=m;i++){
        string a,b;
        cin>>a>>b;
        int u=id[a],v=id[b];
        if(find(u)!=find(v))
            fa[find(u)]=fa[find(v)];
    }
    cin>>k;
    for(int i=1;i<=k;i++){
        string a,b;
        cin>>a>>b;
        int u=id[a],v=id[b];
        if(find(u)!=find(v))
            cout<<"No."<<'\n';
        else cout<<"Yes."<<'\n';
    }
    return 0;
}