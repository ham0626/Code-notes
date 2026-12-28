#include<bits/stdc++.h>
using namespace std;
int c,p,pb,pa1,pa2;
int cnt=1;
int head[100005],disa[100005],disp[100005];
bool vis[100005];
struct Node{
    int fro,to,nxt,val;
}edge[400005];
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
    cin>>c>>p>>pb>>pa1>>pa2;
    for(int i=1;i<=c;i++){
        int a,b,t;
        cin>>a>>b>>t;
        add(a,b,t);
    }
    memset(disa,0x3f3f3f3f,sizeof(disa));
    disa[pa1]=0;
    q.push({-disa[pa1],pa1});
    while(!q.empty()){
        int u=q.top().second;
        q.pop();
        vis[u]=false;
        for(int j=head[u];j;j=edge[j].nxt){
            int v=edge[j].to;
            int w=edge[j].val;
            if(disa[v]>disa[u]+w){
                disa[v]=disa[u]+w;
                if(vis[v]==false){
                    vis[v]=true;
                    q.push({-disa[v],v});
                }
            }
        }
    }
    memset(disp,0x3f3f3f3f,sizeof(disp));
    disp[pb]=0;
    q.push({-disp[pb],pb});
    while(!q.empty()){
        int u=q.top().second;
        q.pop();
        vis[u]=false;
        for(int j=head[u];j;j=edge[j].nxt){
            int v=edge[j].to;
            int w=edge[j].val;
            if(disp[v]>disp[u]+w){
                disp[v]=disp[u]+w;
                if(vis[v]==false){
                    vis[v]=true;
                    q.push({-disp[v],v});
                }
            }
        }
    }
    int ans2=disp[pa1]+disa[pa2];//p-a1-a2
    int ans3=disp[pa2]+disa[pa2];//p-a2-a1
    cout<<min(ans2,ans3);
    return 0;
}