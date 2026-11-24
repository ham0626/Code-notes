#include<bits/stdc++.h>
using namespace std;
const int MAXN=1e5+5;
int t,n;
int fa[2*MAXN];
vector<int> num;
struct op{
    int u,v,e;
}edge[MAXN];
int rnk(int x){
    int l=0,r=num.size()-1;
    while(l<=r){
        int mid=(l+r)/2;
        if(num[mid]>x) r=mid-1;
        else if(num[mid]==x) return mid;
        else l=mid+1;
    }
    return l;
}
int find(int x){
    if(x==fa[x]) return x;
    else return fa[x]=find(fa[x]);
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>t;
    while(t--){
        cin>>n;
        num.clear();
        int cnt=1;
        for(int i=1;i<=n;i++){
            int u,v,e;
            cin>>u>>v>>e;
            edge[cnt].u=u,edge[cnt].v=v,edge[cnt].e=e;
            num.push_back(u);
            num.push_back(v);
            cnt++;
        }
        sort(num.begin(),num.end());
        num.erase(unique(num.begin(),num.end()),num.end());
        for(int i=0;i<num.size();i++) fa[i]=i;
        for(int i=1;i<cnt;i++){
            int u=edge[i].u;
            int v=edge[i].v;
            int e=edge[i].e;
            u=rnk(u),v=rnk(v);
            if(e==1) fa[find(u)]=find(v);
        }
        int flag=0;
        for(int i=1;i<cnt;i++){
            int u=edge[i].u;
            int v=edge[i].v;
            int e=edge[i].e;
            u=rnk(u),v=rnk(v);
            if(e==0){
                if(find(u)==find(v)){
                    flag=1;
                    break;
                }
            }
        }
        if(flag==1) cout<<"NO"<<'\n';
        else cout<<"YES"<<'\n';
    }
    return 0;
}