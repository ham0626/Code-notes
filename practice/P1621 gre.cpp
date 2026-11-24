#include<bits/stdc++.h>
using namespace std;
int a,b,p;
int fa[100005];
bool check(int x){
    if(x==2||x==3) return true;
    for(int i=2;i*i<=x;i++){
        if(x%i==0) return false;
    }
    return true;
}
int find(int x){
    if(x==fa[x]) return x;
    else return fa[x]=find(fa[x]);
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>a>>b>>p;
    for(int i=a;i<=b;i++) fa[i]=i;
    for(int i=p;i<=b;i++){
        if(check(i)){
            int k=1;
            for(int j=((a+i-1)/i)*i;j<=b;j+=i){
                if(j%i==0&&k==1){
                    k=j;
                    continue;
                }
                else if(j%i==0&&k!=1) fa[find(j)]=find(k);
            }
        }
    }
    int ans=0;
    for(int i=a;i<=b;i++){
        if(fa[i]==i) ans++;
    }
    cout<<ans;
    return 0;
}