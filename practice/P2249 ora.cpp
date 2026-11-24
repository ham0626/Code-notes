#include<bits/stdc++.h>
using namespace std;
int n,m;
int num[1000005];
void check(int x){
    int l=1,r=n;
    while(l<=r){
        int mid=(l+r)/2;
        if(num[mid]<x) l=mid+1;
        else r=mid-1;
    }
    if(num[l]==x) cout<<l<<" ";
    else cout<<"-1 ";
    return;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    cin>>n>>m;
    for(int i=1;i<=n;i++) cin>>num[i];
    int op;
    for(int i=1;i<=m;i++){
        cin>>op;
        check(op);
    }
    return 0;
}