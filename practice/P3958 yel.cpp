#include<bits/stdc++.h>
using namespace std;
int t,n,h,r;
int fa[1005];
int xx[1005],yy[1005],zz[1005];
int find(int x){
    if(fa[x]==x) return fa[x];
    else return fa[x]=find(fa[x]);
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>t;
    while(t--){
        int cnt=1;
        cin>>n>>h>>r;
        for(int i=0;i<=n+1;i++) fa[i]=i;
        for(int i=1;i<=n;i++){
            int x,y,z;
            cin>>x>>y>>z;
            xx[cnt]=x,yy[cnt]=y,zz[cnt]=z;
            cnt++;
            if(z<=r) fa[find(i)]=fa[find(0)];//和假点连起来
            if(h-z<=r) fa[find(i)]=fa[find(n+1)];
            for(int j=1;j<i;j++){
                long long sum=1LL*(xx[i]-xx[j])*(xx[i]-xx[j]);
                sum+=1LL*(yy[i]-yy[j])*(yy[i]-yy[j]);
                sum+=1LL*(zz[i]-zz[j])*(zz[i]-zz[j]);
                if(sum<=4LL*r*r){
                    fa[find(j)]=fa[find(i)];
                }
            }
        }
        if(find(0)==find(n+1)) cout<<"Yes"<<'\n';
        else cout<<"No"<<'\n';
    }
    return 0;
}