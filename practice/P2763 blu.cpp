#include<bits/stdc++.h>
using namespace std;
int n,k;
int num[25],head[25];
int gro[20050],belong[30050];
int dep[20050],mt[20050],mj[30050];
int m;
vector<int> test[1005];
queue<int> q;
int bfs(){
    memset(dep,-1,sizeof(dep));
    for(int i=1;i<=n;i++){
        if(mt[i]==0) q.push(i);
    }
    int flag=0;//这一轮有没有新的终点
    //没有就没必要dfs搜了
    while(!q.empty()){
        int u=q.front();
        q.pop();
        if(u<=n){//题库
            for(int i=0;i<test[u].size();i++){
                int v=test[u][i];
                if(dep[v]==-1){
                    dep[v]=dep[u]+1;
                    q.push(v);
                }
            }
        }
        else{
            int v=mj[u];
            if(v==0) flag=1;
            if(dep[v]==-1){
                dep[v]=dep[u]+1;
                q.push(v);
            }
        }
    }
    return flag;
}
bool dfs(int u){
    for(int i=0;i<test[u].size();i++){
        int v=test[u][i];//卷子题号
        int w=mj[v];//题库序号
        if(w==0||(dep[w]==dep[u]+2&&dfs(w)==true)){//先判断层数
            mj[v]=u,mt[u]=v;
            return true;
        }
    }
    dep[u]=-1;//为什么要还原
    return false;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>k>>n;
    int top=1;
    for(int i=1;i<=k;i++){
        cin>>num[i];
        m+=num[i];
        for(int j=n+top;j<=n+top+num[i]-1;j++){
            belong[j]=i;
        }
        head[i]=n+top;
        top+=num[i];
    }
    for(int i=1;i<=n;i++){
        int p;
        cin>>p;
        for(int j=1;j<=p;j++){
            int c;
            cin>>c;
            for(int k=head[c];k<head[c]+num[c];k++){
                test[i].push_back(k);
            }
        }
    }
    while(bfs()){
        for(int i=1;i<=n;i++){
            if(mt[i]==0)
            dfs(i);
        }
    }
    int flag=0;
    for(int i=n+1;i<=n+m;i++){//卷子
        if(mj[i]==0){
            flag=1;
            break;
        }
    }
    if(flag==1){
        cout<<"No Solution!";
        return 0;
    }
    for(int i=1;i<=k;i++){
        cout<<i<<":";
        for(int j=head[i];j<head[i]+num[i];j++) cout<<" "<<mj[j];
        cout<<"\n";
    }
    return 0;
}