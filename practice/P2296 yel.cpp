#include<bits/stdc++.h>
using namespace std;
const int MAXN=1e4+5;
int n,m,s,t;
int cnt1=1,cnt2=1;
int head1[MAXN],head2[MAXN],dis[MAXN];
bool vis[MAXN],ok[MAXN];
struct Node1{
    int fro,to,nxt;
}edge1[20*MAXN];//反图
struct Node2{
    int fro,to,nxt;
}edge2[20*MAXN];//正图
queue<int> q;
void add1(int u,int v){
    edge1[cnt1].fro=u,edge1[cnt1].to=v;
    edge1[cnt1].nxt=head1[u];
    head1[u]=cnt1;
    cnt1++;
}
void add2(int u,int v){
    edge2[cnt2].fro=u,edge2[cnt2].to=v;
    edge2[cnt2].nxt=head2[u];
    head2[u]=cnt2;
    cnt2++;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    memset(dis,0x3f,sizeof(dis));
    cin>>n>>m;
    for(int i=1;i<=m;i++){
        int x,y;
        cin>>x>>y;
        add1(y,x);//反图
        add2(x,y);
    }
    cin>>s>>t;
    q.push(t);//走反图看哪些能到
    vis[t]=true;
    while(!q.empty()){
        int u=q.front();
        q.pop();
        for(int i=head1[u];i;i=edge1[i].nxt){
            int v=edge1[i].to;
            if(vis[v]==true) continue;
            else{
                q.push(v);
                vis[v]=true;
            }
        }
    }
    q.push(s);
    dis[s]=0;
    while(!q.empty()){
        int u=q.front();
        q.pop();
        for(int i=head2[u];i;i=edge2[i].nxt){
            int v=edge2[i].to;
            if(vis[v]==false) ok[u]=true;
        }
        if(ok[u]==true) continue;
        for(int i=head2[u];i;i=edge2[i].nxt){
            int v=edge2[i].to;
            if(dis[v]>dis[u]+1){
                dis[v]=dis[u]+1;
                q.push(v);
            }
        }
    }
    if(dis[t]==0x3f3f3f3f) cout<<"-1";
    else cout<<dis[t];
    return 0;
}