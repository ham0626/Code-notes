#include<bits/stdc++.h>
using namespace std;
int d,p,c,f,s;
int cnt=1;
int head[225],mx[225],app[225];
bool inq[225];
queue<int> q;
struct Node{
    int fro,to,nxt,val;
}edge[505];
void add(int u,int v,int w){
    edge[cnt].fro=u,edge[cnt].to=v,edge[cnt].val=w;
    edge[cnt].nxt=head[u];
    head[u]=cnt;
    cnt++;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>d>>p>>c>>f>>s;
    for(int i=1;i<=p;i++){
        int u,v;
        cin>>u>>v;
        add(u,v,0);
    }
    for(int i=1;i<=f;i++){
        int u,v,w;
        cin>>u>>v>>w;
        add(u,v,w);
    }
    mx[s]=d;
    q.push(s);
    int flag=0;
    while(!q.empty()){
        int u=q.front();
        q.pop();
        inq[u]=false;
        for(int i=head[u];i;i=edge[i].nxt){
            int v=edge[i].to;
            int w=edge[i].val;
            if(mx[v]<mx[u]+d-w){
                mx[v]=mx[u]+d-w;
                if(inq[v]==false){
                    app[v]++;
                    inq[v]=true;
                    if(app[v]>c+1){
                        flag=1;
                        break;
                    }
                    q.push(v);
                }
            }
            if(flag==1) break;
        }
        if(flag==1) break;
    }
    if(flag==1){
        cout<<"-1";
        return 0;
    }
    int maxx=0;
    for(int i=1;i<=c;i++){
        maxx=max(maxx,mx[i]);
    }
    cout<<maxx;
    return 0;
}