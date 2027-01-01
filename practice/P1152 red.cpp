#include<bits/stdc++.h>
using namespace std;
int n;
int a[1005],vis[1005];
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n;
    for(int i=1;i<=n;i++) cin>>a[i];
    for(int i=1;i<n;i++){
        int t=abs(a[i]-a[i+1]);
        vis[i]=t;
    }
    sort(vis+1,vis+n);
    for(int i=1;i<n;i++){
        if(vis[i]-vis[i-1]!=1){
            cout<<"Not jolly";
            return 0;
        }
    }
    cout<<"Jolly";
    return 0;
}