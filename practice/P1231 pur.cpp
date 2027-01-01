#include<bits/stdc++.h>
using namespace std;
int n1,n2,n3,m1,m2;
int cnt=2;
int head[40005],dep[40005],cur[40005];
//源点0
//val=1
//练习册1~1e4
//val=1
//书入1e4+1~2e4
//val=1
//书出2e4+1~3e4
//答案3e4+1~4e4
//val=1
//汇点40003
struct Node{
    int fro,to,nxt;
    long long val;
}edge[200005];
queue<int> q;
void add(int u,int v,int w){
    edge[cnt].fro=u,edge[cnt].to=v,edge[cnt].val=w;
    edge[cnt].nxt=head[u];
    head[u]=cnt;
    cnt++;
    edge[cnt].fro=v,edge[cnt].to=u;
    edge[cnt].nxt=head[v];
    head[v]=cnt;
    cnt++;
    return;
}
bool bfs(){
    for(int i=0;i<=40003;i++) dep[i]=-1;
    dep[0]=0;
    q.push(0);
    while(!q.empty()){
        int u=q.front();
        q.pop();
        for(int i=head[u];i;i=edge[i].nxt){
            int v=edge[i].to;
            int w=edge[i].val;
            if(dep[v]==-1&&w>0){
                dep[v]=dep[u]+1;
                q.push(v);
            }
        }
    }
    if(dep[40003]==-1) return false;
    else return true;
}
long long dfs(int u,long long r){
    if(u==40003) return r;
    for(int i=cur[u];i;i=edge[i].nxt){
        int v=edge[i].to;
        long long w=edge[i].val;
        if(dep[v]==dep[u]+1&&w>0){
            long long d=dfs(v,min(w,r));
            if(d>0){
                edge[i].val=w-d;
                edge[i^1].val+=d;
                return d;
            }
        }
        cur[u]=edge[i].nxt;
    }
    return 0;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n1>>n2>>n3;
    cin>>m1;
    for(int i=1;i<=m1;i++){
        int x,y;//书 练习册
        cin>>x>>y;
        add(y,x+10000,1);
    }
    cin>>m2;
    for(int i=1;i<=m2;i++){
        int x,y;//书 答案
        cin>>x>>y;
        add(20000+x,y+30000,1);
    }
    for(int i=1;i<=n2;i++) add(0,i,1);//源点 练习册
    for(int i=1;i<=n1;i++) add(i+10000,i+20000,1);//书
    for(int i=1;i<=n3;i++) add(i+30000,40003,1);//答案
    int ans=0;
    while(bfs()){
        int r;
        for(int i=0;i<=40003;i++) cur[i]=head[i];
        while(r=dfs(0,1e9)) ans+=r;
    }
    cout<<ans;
    return 0;
}