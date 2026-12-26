#include<bits/stdc++.h>
using namespace std;
int p;
int cnt=1;
int head[60],dis[60];
struct Node{
    int fro,to,nxt,val;
}edge[20005];
priority_queue<pair<int,int>> q;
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
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    memset(dis,0x3f,sizeof(dis));
    cin>>p;
    for(int i=1;i<=p;i++){
        char u,v;
        int w;
        cin>>u>>v>>w;
        add(u-'A',v-'A',w);
    }
    dis['Z'-'A']=0;
    q.push({-dis['Z'-'A'],'Z'-'A'});
    while(!q.empty()){
        int u=q.top().second;
        q.pop();
        for(int i=head[u];i;i=edge[i].nxt){
            int v=edge[i].to;
            int w=edge[i].val;
            if(dis[v]>dis[u]+w) {
                dis[v]=dis[u]+w;
                q.push({-dis[v],v});
            }
        }
    }
    int id=0;
    int ans=0x3f3f3f3f;
    for(int i=0;i<25;i++){
        if(dis[i]<ans){
            ans=dis[i];
            id=i;
        }
    }
    cout<<char(id+'A')<<" "<<ans;
    return 0;
}