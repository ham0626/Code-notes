#include<bits/stdc++.h>
using namespace std;
int n;
char lc[30],rc[30];
void dfs(char u){
    cout<<u;
    char l=lc[u-'a'];
    char r=rc[u-'a'];
    if(l!='*') dfs(l);
    if(r!='*') dfs(r);
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n;
    char root;
    for(int i=1;i<=n;i++){
        char u,l,r;
        cin>>u>>l>>r;
        if(i==1) root=u;
        lc[u-'a']=l;
        rc[u-'a']=r;
    }
    dfs(root);
    return 0;
}