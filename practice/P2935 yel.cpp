#include<bits/stdc++.h>
using namespace std;
int p,f,c;
int cnt=1;
int head[50005],dis[50005][505],lik[50005],tmp[50005];
long long sum[50005];
bool vis[50005];
struct Node{
    int fro,to,nxt,val;
}edge[16005];
void add(int u,int v,int w){
    edge[cnt].fro=u,edge[cnt].to=v,edge[cnt].val=w;
    edge[cnt].nxt=head[u];
    head[u]=cnt;
    cnt++;
    edge[cnt].fro=v,edge[cnt].to=u,edge[cnt].val=w;
    edge[cnt].nxt=head[v];
    head[v]=cnt;
    cnt++;
    return;
}
priority_queue<pair<int,int>> q;
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>p>>f>>c;
    for(int i=1;i<=f;i++) cin>>lik[i];
    for(int i=1;i<=c;i++){
        int a,b,t;
        cin>>a>>b>>t;
        add(a,b,t);
    }
    for(int i=1;i<=f;i++){
        memset(tmp,0x3f3f3f3f,sizeof(tmp));
        tmp[lik[i]]=0;
        q.push({-tmp[lik[i]],lik[i]});
        while(!q.empty()){
            int u=q.top().second;
            q.pop();
            vis[u]=false;
            for(int j=head[u];j;j=edge[j].nxt){
                int v=edge[j].to;
                int w=edge[j].val;
                if(tmp[v]>tmp[u]+w){
                    tmp[v]=tmp[u]+w;
                    if(vis[v]==false){
                        vis[v]=true;
                        q.push({-tmp[v],v});
                    }
                }
            }
        }
        for(int j=1;j<=p;j++) dis[j][i]=tmp[j];
    }
    long long minn=LLONG_MAX;
    int id=0;
    for(int i=1;i<=p;i++){
        for(int j=1;j<=f;j++){
            sum[i]+=1LL*dis[i][j];
        }
        if(sum[i]<minn){
            minn=sum[i];
            id=i;
        }
    }
    cout<<id;
    return 0;
}