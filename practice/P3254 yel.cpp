#include<bits/stdc++.h>
using namespace std;
int m,n;
int cnt=2;
int peo[155],tab[280],dep[1055],cur[1055];//最多1e3*150人
int head[1055];
//源点 0
//单位入 1~150
//w=1
//单位出 151~300
//餐桌入 500+270
//w=c
//餐桌出 1040
//汇点 1050
struct Node{
    int fro,to,nxt,val;
}edge[10000005];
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
    for(int i=0;i<=1050;i++) dep[i]=-1;
    dep[0]=0;
    q.push(0);
    while(!q.empty()){
        int u=q.front();
        q.pop();
        for(int i=head[u];i;i=edge[i].nxt){
            int v=edge[i].to;
            int w=edge[i].val;
            if(w>0&&dep[v]==-1){
                dep[v]=dep[u]+1;
                q.push(v);
            }
        }
    }
    if(dep[1050]==-1) return false;
    else return true;
}
int dfs(int u,int r){
    if(u==1050) return r;
    for(int i=cur[u];i;i=edge[i].nxt){
        int v=edge[i].to;
        int w=edge[i].val;
        if(w>0&&dep[v]==dep[u]+1){
            int d=dfs(v,min(w,r));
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
    cin>>m>>n;
    int sum=0;
    for(int i=1;i<=m;i++) cin>>peo[i],sum+=peo[i];//单位
    for(int i=1;i<=n;i++) cin>>tab[i];//餐桌
    for(int i=1;i<=m;i++) add(0,i,1e9);//源点
    for(int i=1;i<=n;i++) add(i+770,1050,1e9);//汇点
    for(int i=1;i<=m;i++) add(i,i+150,peo[i]);//单位
    for(int i=1;i<=n;i++) add(i+500,i+770,tab[i]);//餐桌
    for(int i=1;i<=m;i++)
        for(int j=1;j<=n;j++)
        add(i+150,j+500,1);
    int ans=0;
    while(bfs()){
        for(int i=0;i<=1050;i++) cur[i]=head[i];
        int r;
        while(r=dfs(0,1e9)) ans+=r;
    }
    if(ans!=sum){
        cout<<"0";
        return 0;
    }
    else cout<<"1"<<'\n';
    for(int i=1;i<=m;i++){//单位入
        int u=i+150;//单位入
    for(int e=head[u];e;e=edge[e].nxt){
        int v=edge[e].to;
        if(v>=501&&v<=500+n&&edge[e].val==0)
            cout<<v-500<< " ";
        }
        cout<<'\n';
    }
    return 0;
}