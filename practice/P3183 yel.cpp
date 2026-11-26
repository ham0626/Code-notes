#include<bits/stdc++.h>
using namespace std;
const int MAXN=100005;
int n,m;
int head[MAXN],dp[MAXN];
int in[MAXN],out[MAXN],re[MAXN];
struct Node{
    int fro,to,nxt;
}edge[2*MAXN];
queue<int> q;
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n>>m;
    int cnt=1;
    for(int i=1;i<=m;i++){
        int u,v;
        cin>>u>>v;
        in[v]++,out[u]++;
        edge[cnt].fro=u,edge[cnt].to=v;
        edge[cnt].nxt=head[u];
        head[u]=cnt;
        cnt++;
    }
    for(int i=1;i<=n;i++){
        re[i]=in[i];
        if(in[i]==0&&out[i]!=0){//起点
            dp[i]=1;
            q.push(i);
        }
    }
    while(!q.empty()){
        int u=q.front();
        q.pop();
        for(int i=head[u];i;i=edge[i].nxt){
            int v=edge[i].to;
            in[v]--;
            dp[v]+=dp[u];
            if(in[v]==0) q.push(v);
        }
    }
    int ans=0;
    for(int i=1;i<=n;i++){
        if(out[i]==0&&re[i]!=0){
            ans+=dp[i];
        }
    }
    cout<<ans;
    return 0;
}