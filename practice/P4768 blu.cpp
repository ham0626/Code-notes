#include<bits/stdc++.h>
using namespace std;
int t,n,m,q,k,s;
//Krustral重构树
//路径上最大边的最小值
//限重/限高能走多远
int head[400005],val[400005],dis[400005],fa[400005];
int rehead[400005];
int up[400005][25],minn[400005],dep[400005];
int num=400010,cnt=1,sum=1;
bool vis[200005];
struct Node{
    int fro,to,a,l,nxt;
}edge[800005];
struct reNode{
    int fro,to,nxt;
}reedge[800005];
bool comp(Node x,Node y){
    return x.a>y.a;
}
int find(int x){
    if(fa[x]==x) return x;
    else return fa[x]=find(fa[x]);
}
void recon(){
    for(int i=1;i<=400004;i++) fa[i]=i;
    sum=1;
    num=n+1;
    for(int i=1;i<cnt;i++){
        int u=edge[i].fro;
        int v=edge[i].to;
        int ru=find(u);
        int rv=find(v);
        if(ru!=rv){
            fa[ru]=fa[rv]=fa[num]=num;
            val[num]=edge[i].a;//海拔
            minn[num]=min(minn[ru],minn[rv]);//最短路
            reedge[sum].fro=num,reedge[sum].to=ru;
            reedge[sum].nxt=rehead[num];
            rehead[num]=sum;
            sum++;
            reedge[sum].fro=num,reedge[sum].to=rv;
            reedge[sum].nxt=rehead[num];
            rehead[num]=sum;
            sum++;
            num++;
        }
    }
}
void dfs(int root){
    stack<pair<int,int> > st;
    st.push({root,0});
    while(!st.empty()){
        int u=st.top().first, f=st.top().second;
        st.pop();
        dep[u]=dep[f]+1;
        up[u][0]=f;
        for(int i=1;i<=24;i++) up[u][i]=up[up[u][i-1]][i-1];
        for(int i=rehead[u];i;i=reedge[i].nxt){
            int v=reedge[i].to;
            if(v==f) continue;
            st.push({v,u});
        }
    }
}

int check(int v,int p){
    for(int i=24;i>=0;i--){
        int e=up[v][i];
        if(e!=0&&val[e]>p)
        v=e;
    }
    return minn[v];
}
priority_queue<pair<int,int>> qu;
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>t;
    while(t--){
        cin>>n>>m;
        memset(dis,0x3f3f3f3f,sizeof(dis));
        memset(val,0x3f3f3f3f,sizeof(val));
        memset(head,0,sizeof(head));
        memset(rehead,0,sizeof(rehead));
        memset(vis,0,sizeof(vis));
        cnt=1;
        for(int i=1;i<=m;i++){
            int u,v,l,a;
            cin>>u>>v>>l>>a;
            val[u]=min(val[u],a);
            val[v]=min(val[v],a);
            edge[cnt].fro=u,edge[cnt].to=v,edge[cnt].l=l,edge[cnt].a=a;
            edge[cnt].nxt=head[u];
            head[u]=cnt;
            cnt++;
            edge[cnt].fro=v,edge[cnt].to=u,edge[cnt].l=l,edge[cnt].a=a;
            edge[cnt].nxt=head[v];
            head[v]=cnt;
            cnt++;
        }
        dis[1]=0;
        qu.push({-dis[1],1});
        while(!qu.empty()){
            int u=qu.top().second;
            qu.pop();
            if(vis[u]==true) continue;
            vis[u]=true;
            for(int i=head[u];i;i=edge[i].nxt){
                int v=edge[i].to;
                if(vis[v]==true) continue;
                if(dis[v]>dis[u]+edge[i].l){
                    dis[v]=dis[u]+edge[i].l;
                    qu.push({-dis[v],v});
                }
            }
        }
        sort(edge+1,edge+cnt,comp);
        for(int i=1;i<=n;i++) minn[i]=dis[i];
        recon();//建重构树
        dfs(num-1);
        cin>>q>>k>>s;
        int lastans=0;
        for(int i=1;i<=q;i++){
            int v,p,vt,pt;
            cin>>v>>p;
            vt=(v+k*lastans-1)%n+1;
            pt=(p+k*lastans)%(s+1);
            lastans=check(vt,pt);
            cout<<lastans<<'\n';
        }
    }
    return 0;
}